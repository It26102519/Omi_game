# Omi Card Game (C)

Command-line implementation of the traditional 4-player Omi trick-taking card game in C11.

## Build & Run (Ubuntu Terminal)

```bash
make
./omi
```

Or compile and run in one step:

```bash
make run
```

To remove the compiled binary:

```bash
make clean
```

## Project Structure

- `include/deck.h`, `src/deck.c`: 32-card deck creation, Fisher-Yates shuffling, suit/rank names.
- `include/player.h`, `src/player.c`: Player state, hand management, suit checks, card playing.
- `include/game.h`, `src/game.c`: Card distribution, trump selection, human input validation, partner & opponent AI strategies, trick winner logic, full deal loop.
- `include/partner.h`, `src/partner.c`: File-based partner interaction (`logs/partner_comm.txt`).
- `include/score.h`, `src/score.c`: Deal scoring, draw carry-over (special 2-point deal), match target (10 points).
- `include/logger.h`, `src/logger.c`: Automatic `logs/` directory creation and match logging (`logs/game.log`).
- `src/main.c`: Match loop and turn/trump rotation.
