require "minitest/autorun"
require "stringio"
require "typing_profile"

class TypingProfileTest < Minitest::Test
  FIXTURE = File.expand_path("fixtures/sample.log", __dir__)

  def profile
    File.open(FIXTURE) { |log| TypingProfile.read(log) }
  end

  def test_read_parses_down_and_up_events
    log = StringIO.new("tp 1000 2 4 d\ntp 1080 2 4 u\n")

    assert_includes TypingProfile.read(log).report, "left middle tap: n=1 median=80ms p90=80ms"
  end

  def test_read_accepts_lines_with_the_qmk_console_prefix
    log = StringIO.new("Keyboardio:Model 100:feed:0000: tp 1200 2 3 d\nKeyboardio:Model 100:feed:0000: tp 1290 2 3 u\n")

    assert_includes TypingProfile.read(log).report, "left index tap: n=1 median=90ms p90=90ms"
  end

  def test_read_skips_lines_that_are_not_key_events
    log = StringIO.new("Waiting for device\ntp 10 0 0 d\nnot a tp line\ntp 90 0 0 u\n")

    taps = TypingProfile.read(log).report.grep(/ tap: /)

    assert_equal [ "left thumb tap: n=1 median=80ms p90=80ms" ], taps
  end

  def test_fingers_map_every_matrix_position_to_a_hand_and_finger
    labels = (0..7).flat_map { |row| (0..7).map { |col| TypingProfile::FINGERS.fetch([ row, col ]) } }

    assert_equal 64, labels.size
    assert_equal "left pinky", TypingProfile::FINGERS.fetch([ 2, 7 ])
    assert_equal "left middle", TypingProfile::FINGERS.fetch([ 2, 4 ])
    assert_equal "left index", TypingProfile::FINGERS.fetch([ 2, 3 ])
    assert_equal "right pinky", TypingProfile::FINGERS.fetch([ 6, 0 ])
    assert_equal "right ring", TypingProfile::FINGERS.fetch([ 6, 2 ])
    assert_equal "right thumb", TypingProfile::FINGERS.fetch([ 7, 7 ])
  end

  def test_fingers_put_the_inner_column_under_the_index_finger_and_name_the_palm_keys
    assert_equal "left index", TypingProfile::FINGERS.fetch([ 1, 1 ])
    assert_equal "right index", TypingProfile::FINGERS.fetch([ 6, 6 ])
    assert_equal "left palm", TypingProfile::FINGERS.fetch([ 3, 1 ])
    assert_equal "right palm", TypingProfile::FINGERS.fetch([ 7, 6 ])
    assert_equal "left thumb", TypingProfile::FINGERS.fetch([ 1, 0 ])
  end

  def test_report_lists_gaps_overlaps_and_tap_lengths_per_finger
    report = profile.report

    assert_includes report, "left index gap: n=1 median=200ms p90=200ms"
    assert_includes report, "right ring gap: n=1 median=10ms p90=10ms"
    assert_includes report, "right ring overlap: n=1 median=60ms p90=60ms"
    assert_includes report, "left middle tap: n=2 median=80ms p90=85ms"
    refute(report.any? { |line| line.start_with?("right middle overlap") })
  end

  def test_suggestions_derive_from_the_measured_percentiles
    assert_equal({ tapping_term: 230, flow_tap_term: 200, shift_flow_tap_term: 150 }, profile.suggestions)
  end

  def test_empty_log_is_refused_with_a_readable_message
    error = assert_raises(TypingProfile::Error) { TypingProfile.read(StringIO.new("nothing here\n")) }

    assert_match(/no key events/, error.message)
  end
end
