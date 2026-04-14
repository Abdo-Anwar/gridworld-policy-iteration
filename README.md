# Grid‑World Reinforcement Learning (Value & Policy Iteration)

Grid‑world Markov Decision Process solved using **Value Iteration** and **Policy Iteration**
under stochastic transitions and discounted rewards.

---

## Project Overview

This project implements a classical **Reinforcement Learning Grid‑World environment**
formulated as a **Markov Decision Process (MDP)**.

The agent operates in a 5×5 world with probabilistic transitions and aims to maximize
its expected long‑term reward using **dynamic programming** techniques.

Two optimal control methods are implemented and compared:
- **Value Iteration**
- **Policy Iteration**

---

## Environment Description

- **Grid size:** 5 × 5
- **Actions:** Up, Down, Left, Right
- **Discount factor:** γ = 0.95
- **Terminal states:**  
  - Cell (0,0) with reward **R1**
  - Cell (0,4) with reward **R2**

### Transition Model
Actions are **stochastic**:
- 70% → intended direction  
- 10% → each of the other three directions  
- Hitting a wall results in **no movement**

---

## Algorithms Implemented

### Value Iteration
- Iteratively applies the Bellman optimality equation
- Updates state values until convergence
- Extracts the optimal policy from the final value function

### Policy Iteration
- Starts from a **random initial policy**
- Alternates between:
  - **Policy Evaluation**
  - **Policy Improvement**
- Converges to the same optimal policy as Value Iteration

---

## Experimented Reward Configurations

The algorithms were tested under different terminal rewards:

| Case | R1 | R2 |
|------|----|----|
| 1    | 100| 110|
| 2    | 10 | 100|
| 3    | 1  | 10 |
| 4    | 10 | 15 |

---

## Observations & Insights

- When **R2 >> R1**, policies strongly favor moving toward R2.
- With high discount factor (0.95), the agent prefers **long‑term rewards** even if farther.
- When both rewards are small, the policy prioritizes accumulating intermediate rewards
  instead of quickly reaching a terminal state.
- **Policy Iteration and Value Iteration converge to identical optimal policies** in all cases.

---

## Example Output

Figure — State values and optimal policy for different reward configurations.


![Case 1](assets/results_case1.png)
 
![Case 2](assets/results_case2.png)
 
![Case 3](assets/results_case3.png)

![Case 4](assets/results_case4.png)

(*Screenshots can be extracted from the included report and placed under `assets/`.*)

---

## Project Structure

```
.
├── main.cpp        # Value Iteration + Policy Iteration (MDP Solver)
├── bounc.cpp       # Alternative policy iteration implementation
├── Report 4.pdf    # Experimental results and explanations
├── README.md
└── assets/         # Result screenshots (optional)
```

---

## How to Run

Compile and run using any C++ compiler:

```bash
g++ main.cpp -o gridworld
./gridworld
```

or:

```bash
g++ bounc.cpp -o gridworld
./gridworld
```

---

## Notes

- This project focuses on **dynamic programming methods**, not learning from experience.
- Stochastic transitions highlight the effect of uncertainty on optimal policies.
- Value Iteration and Policy Iteration produce identical optimal solutions.

---

> This project was implemented as a collaborative exploration of reinforcement learning and MDPs.

---

## Author

**Abdelrhman Anwar**  
Data Engineer

📧 **Email:** <abd.ahm.anwar@gmail.com>  
🔗 **LinkedIn:** <https://www.linkedin.com/in/abdelrhman-anwar>

---