# Typing practice text

Type this text at your normal speed, without stopping to think about the keyboard. Flash the `TYPING_PROFILE` build first, run `qmk console` with its output saved to a file outside this repository, and type into any text editor. The log records which keys you press and when, so the text can be rebuilt from it: treat the log as private and delete it after `bin/typing-profile` has printed its numbers. Flash the default build afterwards.

## English

The quick brown fox jumps over the lazy dog while the shy clerk checks whether every package was shipped on Tuesday. She said, "Claude should handle the weekend deploy, but only after the tests are green." Hello, World! Why would anyone type slowly when the rolling rhythm of the home row is so comfortable? He sighed: well-known facts, long-term plans, and half-finished sentences.

Please send the second report to Henry and Susan before noon (or after lunch, if the meeting runs late). Their number is 555-0143, the room is B-204, and the total came to $1,284.50, which is 12% more than last year.

## Nederlands

De snelle bruine vos springt over de luie hond terwijl de buurman zijn fiets repareert. Wat een heerlijk weer vandaag! Zullen we na het werk nog even een kopje koffie drinken, of heb je daar geen tijd voor? Ik denk dat het goed komt, maar we moeten het wel samen doen.

Het ijs is gesmolten, de zon schijnt en de kinderen spelen buiten tot het donker wordt. Hun nieuwe huis heeft drie slaapkamers, een tuin en een schuur.

## Ruby

```ruby
class Order < ApplicationRecord
  belongs_to :customer
  has_many :lines, dependent: :destroy

  scope :open, -> { where(closed_at: nil) }

  def total
    lines.sum { |line| line.price * line.quantity }
  end

  def close(at: Time.current)
    update!(closed_at: at) unless closed?
  end
end

puts Order.open.map(&:total).inspect
```

## Markdown

# Release notes

- **Fixed:** the `Tab` key no longer repeats (see [issue #12](https://example.com/issues/12)).
- *Added:* a typing profile, with 3 new tests.
- Changed: the default timeout is now > 250 ms, not <= 200 ms.

> One line per paragraph, and the renderer wraps it.

## LaTeX

```latex
\begin{equation}
  \int_0^1 x^2 \, dx = \frac{1}{3}, \qquad e^{i\pi} + 1 = 0
\end{equation}
```

Let $f(x) = \sum_{k=0}^{n} a_k x^k$ be a polynomial, then $f'(x) = \sum_{k=1}^{n} k a_k x^{k-1}$.

## Symbols

foo(bar), baz[1], {key: "value"}, a_b, c-d, e=f, x != y, x <= y, $HOME/bin, ~/code, #tag, @user, 50% & 100%, a|b, a\b, `code`, "quoted", 'single'.
