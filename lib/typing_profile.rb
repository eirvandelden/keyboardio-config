# Timing statistics of a typing session, read from the console log of the
# TYPING_PROFILE firmware build. Each line is "tp <ms> <row> <col> <d|u>".
class TypingProfile
  class Error < StandardError; end

  Event = Struct.new(
    :time,  #: untyped
    :row,   #: untyped
    :col,   #: untyped
    :down   #: untyped
  )

  LINE = /\btp (\d+) (\d+) (\d+) ([du])\s*\z/
  # A gap this long is a pause, not typing.
  PAUSE_MS = 1000

  # Left half is rows 0-3 and right half rows 4-7 (keyboard.json in the QMK
  # checkout). Each half has the outer pinky column, a pinky, ring and middle
  # finger column, three index columns (the innermost one ends at row 2) and
  # the thumb arc.
  FINGERS = begin
    left = { 7 => "pinky", 6 => "pinky", 5 => "ring", 4 => "middle", 3 => "index", 2 => "index", 1 => "index", 0 => "thumb" }
    right = { 0 => "pinky", 1 => "pinky", 2 => "ring", 3 => "middle", 4 => "index", 5 => "index", 6 => "index", 7 => "thumb" }
    positions = {}
    (0..7).each do |row|
      (0..7).each do |col|
        hand, names = row < 4 ? [ "left", left ] : [ "right", right ]
        positions[[ row, col ]] = "#{hand} #{names.fetch(col)}"
      end
    end
    # Row 3 of the innermost index column is the palm key.
    positions[[ 3, 1 ]] = "left palm"
    positions[[ 7, 6 ]] = "right palm"
    positions.freeze
  end

  #: (IO log) -> TypingProfile
  def self.read(log)
    events = log.each_line.filter_map do |line|
      match = LINE.match(line)
      Event.new(match[1].to_i, match[2].to_i, match[3].to_i, match[4] == "d") if match
    end
    raise Error, "no key events found in the log; was it recorded with the TYPING_PROFILE build?" if events.empty?

    new(events)
  end

  private_class_method :new

  #: (Array[Event] events) -> void
  def initialize(events)
    @events = events
  end

  #: () -> Hash[Symbol, Integer]
  def suggestions
    gaps = measurements(:gap).values.flatten
    flow_tap_term = (percentile(gaps, 0.75) || 150).ceil(-1).clamp(80, 200)
    {
      tapping_term: ((percentile(tap_lengths, 0.9) || 100) * 2.5).ceil(-1).clamp(150, 300),
      flow_tap_term: flow_tap_term,
      shift_flow_tap_term: (percentile(gaps, 0.5) || 100).ceil(-1).clamp(50, flow_tap_term)
    }
  end

  #: () -> Array[String]
  def report
    lines = %i[gap overlap tap].flat_map do |metric|
      measurements(metric).sort.map { |finger, values| report_line(finger, metric, values) }
    end
    lines + suggestion_lines
  end

  private

  attr_reader :events #: Array[Event]

  def report_line(finger, metric, values)
    "#{finger} #{metric}: n=#{values.size} median=#{percentile(values, 0.5)}ms p90=#{percentile(values, 0.9)}ms"
  end

  def suggestion_lines
    suggestions.map { |name, value| "suggested #{name.to_s.upcase}: #{value}" }
  end

  def measurements(metric)
    measure = metrics.fetch(metric)
    found = Hash.new { |hash, finger| hash[finger] = [] }
    presses.each_with_index do |press, index|
      value = measure.call(press, index)
      found[press.finger] << value if value
    end
    found
  end

  def metrics
    { gap: method(:gap_for), overlap: method(:overlap_for), tap: method(:tap_for) }
  end

  def tap_lengths
    measurements(:tap).values.flatten
  end

  Press = Struct.new(
    :down_at,     #: untyped
    :up_at,       #: untyped
    :finger,      #: untyped
    :overlapped,  #: untyped
    :held         #: untyped
  )

  # One record per released key press, in press order.
  def presses
    @presses ||= build_presses
  end

  def build_presses
    open = {}
    all = []
    events.each do |event|
      key = [ event.row, event.col ]
      event.down ? all << press_down(open, key, event.time) : open.delete(key)&.up_at = event.time
    end
    all.select(&:up_at)
  end

  # Each press keeps the presses still down when it went down, in press order.
  # Deleting the key before storing it moves a repeated press to the end.
  def press_down(open, key, time)
    open.each_value { |other| other.overlapped = true }
    press = Press.new(time, nil, FINGERS.fetch(key), !open.empty?, open.values)
    open.delete(key)
    open[key] = press
  end

  def gap_for(press, index)
    return if index.zero?

    gap = press.down_at - presses[index - 1].down_at
    gap if gap < PAUSE_MS
  end

  # How long the press overlaps the earlier key that is still down.
  def overlap_for(press, _index)
    holder = press.held.reverse.find { |earlier| earlier.up_at.to_i > press.down_at }
    [ holder.up_at, press.up_at ].min - press.down_at if holder
  end

  def tap_for(press, _index)
    press.up_at - press.down_at unless press.overlapped
  end

  # Nearest-rank percentile; nil for no values.
  def percentile(values, fraction)
    return if values.empty?

    sorted = values.sort
    sorted[(fraction * sorted.size).ceil - 1]
  end
end
