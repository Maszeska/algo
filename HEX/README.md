# Hex Board Analyzer

A C++ command-line analyzer for saved positions in Hex, a two-player connection game. Red tries to connect the left and right edges, while blue tries to connect the top and bottom edges.

## Supported queries

| Query | What it reports |
| --- | --- |
| `BOARD_SIZE` | Side length of the board. |
| `PAWNS_NUMBER` | Total number of red and blue stones. |
| `IS_BOARD_CORRECT` | Whether the stone counts are consistent with alternating turns, with red playing first. |
| `IS_GAME_OVER` | Whether there is a winning connection, with the winner indicated as `YES RED` or `YES BLUE`. |
| `IS_BOARD_POSSIBLE` | Whether the position passes the turn-count and winning-position checks, including whether the winning connection could have appeared on the last move. |
| `CAN_*_WIN_IN_*_MOVE*_WITH_*_OPPONENT` | Short tactical queries for red and blue, in one or two moves, under the naive or perfect opponent rule. Submit these as four-query blocks, in the order shown in [input.txt](input.txt). |

The program reads boards drawn with text characters. It follows chains of same-color stones using depth-first search across the six neighboring cells. It checks hypothetical positions by placing stones on empty cells, testing for a connection, and undoing the placement. In the perfect-opponent checks it considers defensive replies. The search covers the one- and two-move cases in the coursework.

## Example

Supply the empty one-cell board and query its size:

```text
 ---
<   >
 ---
BOARD_SIZE
```

The expected result is `1`. For tactical examples, use the four-query blocks in [input.txt](input.txt). One way to use the analyzer is to compare the same puzzle position under both opponent rules and check whether an apparent quick win survives a defensive reply.

## Build and run

Use CMake 3.26 or newer and a C++20 compiler. Run from this directory on macOS or Linux.

```bash
cmake -S . -B build
cmake --build build
./build/HEX < input.txt
```
