# 💱 Currency Arbitrage Detector

This project implements a **currency arbitrage detector** using graph theory and the **Bellman-Ford algorithm**.

It identifies profitable trading cycles (arbitrage opportunities) in a network of currency exchange rates.

---

## 🚀 Overview

In currency markets, **arbitrage** occurs when you can:

USD → EUR → GBP → USD

and end up with **more money than you started with**.

This program models currencies as a graph and detects such opportunities automatically.

---

## 🧠 Core Idea

Exchange rates are **multiplicative**, but graph algorithms work with **additive weights**.

So we transform rates using:

    weight = -log(rate)

### Why?

- Multiplication → Addition
- Profit (>1 product) → Negative cycle

👉 If a **negative cycle exists**, arbitrage is possible.

---

## 📊 Algorithm Used

### Bellman-Ford Algorithm

The program:

1. Converts exchange rates using `-log(rate)`
2. Runs Bellman-Ford for `n` iterations
3. Detects if further relaxation is possible
4. Extracts the negative cycle

---

## 📥 Input Format

The program reads multiple test cases:

```
n m
currency1 currency2 ... currencyN
u1 v1 r1
u2 v2 r2
...
um vm rm
```

### Parameters:

- `n` → number of currencies
- `m` → number of exchange rates
- `currency names` → identifiers (not directly used in output)
- `u v r` → exchange rate from currency `u` to `v`
- indices are **1-based**

---

## 📤 Output

### Case 1 — No arbitrage:

```
No negative cycle
```

### Case 2 — Arbitrage found:

```
k
v1 v2 v3 ... vk
```

Where:
- `k` = number of nodes in the cycle
- `v1 ... vk` = indices of currencies forming arbitrage loop

---

## 🔁 Example

### Input

```
3 3
USD EUR GBP
1 2 0.9
2 3 0.8
3 1 1.5
```

### Interpretation

USD → EUR → GBP → USD

Product:
0.9 × 0.8 × 1.5 = **1.08 > 1**

✔ Arbitrage exists

### Output

```
3
1 2 3
```

---

## ⚙️ How It Works

### Step 1 — Graph Construction

Each edge:

    u → v with weight = -log(rate)

### Step 2 — Relaxation

```
if dist[u] + weight < dist[v]:
    update
```

### Step 3 — Cycle Detection

If relaxation still possible after `n` iterations:

→ Negative cycle exists

### Step 4 — Cycle Reconstruction

Uses `parent[]` to backtrack and recover the cycle.

---

## 🛠️ Compilation & Execution

### Compile

```bash
g++ -std=c++11 source.cpp -o arbitrage
```

### Run

```bash
./arbitrage
```

Or with file input:

```bash
./arbitrage < input.txt
```

---

## 📌 Key Properties

- Detects **any arbitrage opportunity**
- Works with **floating point exchange rates**
- Uses **log transformation for numerical stability**
- Time complexity: **O(n * m)**

---

## 🧩 Applications

- Financial trading systems
- Cryptocurrency arbitrage
- Market inefficiency detection
- Graph cycle analysis

---

## ⚠️ Limitations

- Output uses node indices (not names)
- Floating point precision may affect edge cases
- Not optimized for extremely large graphs

---

## 📄 License

MIT License
