**TP4 Answers**

**Exercise 4 Explanations**
Barriers limit scalability because all threads must wait for the slowest one at each synchronization point, so load imbalance and system noise accumulate into idle time.
Using `nowait` removes the implicit barrier, which can improve performance when the next work is independent. It becomes dangerous if later code reads data that has not been produced by all threads, causing races or partial results.
