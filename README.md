# 502 Card Game (C++ Console Edition)

A two-player tactical card game built in C++ for the Windows terminal. Play against a friend in local pass-and-play mode or challenge a smart computer opponent, featuring color-coded ASCII cards, penalty stacking, and a persistent top-10 leaderboard.

---

## Game Rules

### Objective
* **2 Players:** Compete in **Vs Player** (2 humans sharing one screen) or **Vs Computer** (1 human vs. AI).
* **Standard 52-Card Deck:** Each player is dealt **7 cards** at the start of every round.
* **Winning a Round:** Be the first player to empty your hand, or play the **7 of Hearts (`7H`)** to win the round immediately.
* **Winning the Match:** At the end of each round, the loser adds the penalty points of all cards left in their hand to their cumulative score. Once a player reaches **502 points or more**, they are eliminated and the player with the lower total wins the match.

### Turn Gameplay
1. Match the top card on the discard pile by **suit** (`S`, `H`, `D`, `C`) or **rank** (`A`, `2`–`10`, `J`, `Q`, `K`).
2. If you cannot play—or choose not to—enter `0` to draw a card from the draw pile (which ends your turn).
3. When the draw pile runs out, all cards in the discard pile except the top card are automatically reshuffled back into the draw pile.

### Special Action Cards
| Card | Effect | How to Counter / Answer |
| :--- | :--- | :--- |
| **`2`** | Next player must draw **2 cards**. | Play another **`2`** to stack the penalty (`+2`, `+4`, `+6`...), or enter `0` to draw all pending cards. |
| **Ace of Spades (`AS`)** | Next player must draw **5 cards**. | Play **any other Ace** to pass the 5-card penalty on, or enter `0` to draw 5 cards. |
| **`8`** | Next player's turn is **skipped**. | Play another **`8`** to bounce the skip back, or enter `0` to accept the skip. |
| **Jack (`J`)** | Can be played on **any card** (when no penalty/skip is active). Choose the next suit. | Play a card of the demanded suit, another **Jack**, or the **7 of Hearts**, or enter `0` to draw. |
| **7 of Hearts (`7H`)** | Can be played on **any card** (when no penalty/skip is active) to **win the round instantly**. | Cannot be countered—ends the round immediately. |

> **Note:** An active draw penalty (`2` or `AS`) or skip (`8`) must be answered first—you cannot play a Jack or the `7H` to escape a pending penalty.

### Card Penalty Values
When a round ends, leftover cards in the losing player's hand add to their total score:
* **7 of Hearts (`7H`) & Ace of Spades (`AS`):** `100 points`
* **Any `2`, `8`, or Jack (`J`):** `30 points`
* **Other Aces (`AH`, `AD`, `AC`):** `20 points`
* **`10`, Queen (`Q`), or King (`K`):** `10 points`
* **`3`, `4`, `5`, `6`, `9`, and non-Heart `7`s:** `5 points`

---

## Key Features & Implementation

* **Color-Coded Console UI (`<windows.h>`):**
  * **Playable Cards:** Highlighted with a **Light Green** border so legal moves stand out immediately.
  * **Unplayable Cards:** Dimmed in **Grey**.
  * **Suit & Player Colors:** Hearts and Diamonds render in **Light Red**; players customize their display names in **Blue**, **Cyan**, **Magenta**, or **Yellow**.
* **Computer Opponent Logic:**
  * Evaluates all legal moves and prioritizes playing the `7H` for an instant round win, followed by shedding the highest-penalty cards first.
  * When playing a Jack, counts suits in hand and demands whichever suit it holds the most.
* **Integer Card Encoding (`0–51`):**
  * Represents every card compactly as a single integer: `suit = card / 13` (`0–3`) and `value = card % 13` (`0–12`), using pure 1D/2D arrays and pass-by-reference state management.
* **Persistent Leaderboard (`highscores.txt`):**
  * Automatically records human match winners and maintains the **Top 10 lowest scores** sorted from best to worst.
* **Input Validation:**
  * Guards all menus, player setup choices, suit selections, and card moves against invalid numbers or non-numeric input.

---

## Project Structure

```text
├── main.cpp           # Full source code (game engine, AI logic, console renderer, file I/O)
├── highscores.txt     # Auto-generated file storing the top 10 lowest winning scores
└── README.md          # Project documentation