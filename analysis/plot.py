import pandas as pd
data = pd.read_csv("data.csv")
print(data.head(5))

import matplotlib.pyplot as plt

seconds = data["time_ms"]/ 1000
fig, ax = plt.subplots()
fig.set_facecolor("#7a5147")
ax.set_facecolor("#211f1f")

plt.plot(seconds, data["gas_raw"], label="Gas", color="#6399c0", linewidth=4)
plt.plot(seconds, data["dust_raw"], label = "Dust", color="white", linewidth=2)

plt.title("Air Quality Data", color="white")
plt.grid(True)
plt.xlabel("Time [seconds]", color="white")
plt.ylabel("Gas and Dust [RAW (0-4095)]", color="white")
plt.legend()
plt.show()