# SmartPuck

<img src="assets/smartpuck.png" alt="SmartPuck" align="right" width="180">

My first AI agent written in C, from scratch.

SmartPuck is an agent living on a 2D grid, controlled by a small neural network. She has an energy budget that decreases with each step. Food replenishes energy, and traps cause instant death. The objective is to maximize food collected before energy is depleted.

She is trained with **machine learning**, through **neuroevolution**: A whole population of random brains is tested, the best ones are kept and slightly mutated, and generation after generation, the brains get better at surviving.

<p>
  <img src="assets/brain.png" alt="Live view of SmartPuck's neural network" width="700">
  <br>
  <em>The live view of the brain, here a random one from generation 0</em>
</p>

*During the demo, a window shows the neural network thinking in real time. Each circle is a neuron with its current value: green when positive, red when negative, faded when close to 0. Each line is a weight, colored by its sign and thicker when stronger. The gold ring marks the direction she picks. This random brain senses a wall above her (`danger haut = 1`) and still decides to go up: that's what evolution has to fix.*

---

## Running the project

Requires [raylib](https://www.raylib.com/) for the brain window:

```bash
brew install raylib pkg-config
```

```bash
make run
```

`make` builds the `build/smartpuck` executable; `make run` builds and runs it; `make clean` removes generated files.

The program first trains the population, printing for each generation:

```
generation 49:
	max fitness -> 277.00
	average fitness -> 118.79
```

- `max fitness`: score of the best brain of the generation.
- `average fitness`: average score of the whole population.

Once training is over, the champion plays live: the map in the terminal, her brain in a separate window.

With 100 generations, the average fitness more than doubles (46 → ~110). After 5000 generations, the champion **ate 256 times in a single life**.

---

## How it works

World
A grid surrounded by rocks, with food and traps placed at random. Eaten food respawns somewhere else.

| cell | symbol | effect |
|---|---|---|
| empty | ` ` | -1 energy (every step costs a little) |
| rocks | `*` | -1 energy, SmartPuck bumps into it and doesn't move |
| food | `o` | +15 energy (capped), counts as a meal |
| trap | `x` | instant death |

A **life** starts on a new random map, with SmartPuck on a random empty cell. It ends when her energy reaches 0 or after `MAX_STEP` steps.

Sensors
SmartPuck doesn't know where she is. At each step she gets 6 numbers:

| sensor | value |
|---|---|
| `danger haut`, `danger bas`, `danger gauche`, `danger droite` | 1 if the neighboring cell is a rock or a trap, 0 otherwise |
| `feed dy`, `feed dx` | direction of the nearest food, divided by the map size so it fits in [-1, 1] |

### Brain
6 inputs → 8 hidden neurons → 4 outputs (up, down, left, right).

```
hidden = tanh(bias + Σ weight × sensor)
output = bias + Σ weight × hidden
```

She takes the direction with the highest output. The hidden neurons act as small **situation detectors** ("wall on the left and food on the left"), and `tanh` keeps them between -1 and 1.

### Fitness
```
fitness = meals × MAX_STEP + steps survived
```

One more meal is worth more than all the steps a life can contain. Steps only break ties between creatures that ate the same amount, rewarding the one that stayed alive longer.

Each brain plays **10 lives** on 10 different maps, and its fitness is the average. With a single life, a brain that spawned next to three pieces of food would look like a genius out of pure luck.

### Evolution
Each generation:
1. the 100 brains are evaluated;
2. they are sorted by fitness;
3. the 10 best (the **elite**) are kept as they are;
4. the other 90 are replaced by copies of the elite, with **mutations**: each weight has a 10% chance of being nudged by a random amount between -0.3 and +0.3.

The elite is re-evaluated on new maps every generation, so a lucky brain doesn't stay on top for long.

---

## Settings

| parameter | file | value | role |
|---|---|---|---|
| `WORLD_X_MAX`, `WORLD_Y_MAX` | `world.h` | 30 × 20 | map size |
| `NB_FEED`, `NB_TRAP` | `world.h` | 7, 4 | number of food cells and traps |
| `START_ENERGY`, `MAX_ENERGY` | `smartpuck.h` | 30, 50 | energy at birth, energy cap |
| `REWARD_FEED` | `smartpuck.h` | 15 | energy given by one meal |
| `MAX_STEP` | `smartpuck.h` | 100 | maximum length of a life during training |
| `NB_HIDDEN_NEURON` | `brain.h` | 8 | size of the hidden layer |
| `MUTATION_RATE`, `MUTATION_STRENGTH` | `brain.h` | 0.1, 0.3 | how often and how much weights mutate |
| `POP_SIZE`, `NB_ELITE` | `main.c` | 100, 10 | population size, number of survivors |
| `NB_GEN` | `main.c` | 500 | number of generations |
| `NB_LIVES` | `main.c` | 10 | lives played to evaluate one brain |

---

## Code layout

| file | contents |
|---|---|
| `src/world.c`, `include/world.h` | the grid, cell types, map generation, food respawn |
| `src/smartpuck.c`, `include/smartpuck.h` | the creature: spawning, moving, energy, sensors |
| `src/brain.c`, `include/brain.h` | the neural network: random brains, thinking, mutation |
| `src/render.c`, `include/render.h` | terminal display of the map |
| `src/render_brain.c`, `include/render_brain.h` | live window of the neural network (raylib) |
| `src/main.c` | fitness, evaluation, the evolution loop and the final demo |

---

## License

Released under the [MIT License](LICENSE).
