# P01 — Video Poker (Jacks or Better)

**Game chosen:** Video Poker (Jacks or Better).

## Design

```
GameView (abstract)  <-- ConsoleView (cout/cin), TuiView (FTXUI)
                              |  both only talk to
                         VideoPoker  --has-a--> Deck, Hand --has-a--> Card
```

| File | Role |
|------|------|
| `Hand.hpp/.cpp` | 5 cards by composition (`addCard`, `replace`, `clear`, `size`, `at` throws `out_of_range`) |
| `VideoPoker.hpp/.cpp` | The rules + state machine (`Phase::Betting / Holding / GameOver`). No I/O. |
| `ConsoleView.hpp/.cpp` | ASCII `cout`/`getline` view, survives garbage input |
| `TuiView.hpp/.cpp` | FTXUI view. Renderer only reads; key handler is one game call per key |
| `Tests.hpp/.cpp` | `runTests()` with PASS/FAIL lines |
| `main.cpp` | Holds a `std::unique_ptr<GameView>`; picks the view at run time |

Every public action (`deal`, `toggleHold`, `draw`, `restart`) checks the phase and returns
`false` without changing anything if it isn't allowed.

## Build and run

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/game            # FTXUI terminal UI
./build/game --text     # plain cout/cin version
./build/game --test     # rule tests, prints PASS/FAIL
```

(If you add a `.cpp`, re-run the first command.)

### TUI keys
Betting: `↑/↓` change bet, `Enter` deal. Holding: `←/→` move, `Space` hold, `Enter` draw.
Game over: `R` play again. `Q` quits anywhere.

### Console commands
Type a bet (1–5, capped by credits); type card numbers like `1 2` to toggle holds;
press Enter to draw; `q` quits.

## Screenshot

_(add your TUI screenshot here)_

## Changes to Card / Deck
None.

Small additions beyond the suggested interface: `bet()`, `maxBet()`, `restart()`
(GameOver -> Betting) and `setNextDeck()` (testing hook for stacked decks, Betting phase only).

## Known issues / honesty section
- _(fill in after you run the TUI on your machine)_
