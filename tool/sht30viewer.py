import socket
import re
import time
from collections import deque
import matplotlib.pyplot as plt

HOST = "127.0.0.1"
PORT = 19021

pattern = re.compile(r"\$ENV,([-+]?\d+\.\d+),([-+]?\d+\.\d+);")

xs = deque(maxlen=100)
temps = deque(maxlen=100)
hums = deque(maxlen=100)

plt.ion()
fig, ax = plt.subplots()
line_temp, = ax.plot([], [], label="Temp C")
line_hum, = ax.plot([], [], label="Humidity %")
ax.legend()
ax.set_xlabel("sample")
ax.set_ylabel("value")

buf = ""
count = 0

with socket.create_connection((HOST, PORT)) as s:
    s.settimeout(0.5)

    while True:
        try:
            data = s.recv(1024).decode(errors="ignore")
            buf += data
        except socket.timeout:
            pass

        for m in pattern.finditer(buf):
            temp = float(m.group(1))
            hum = float(m.group(2))

            xs.append(count)
            temps.append(temp)
            hums.append(hum)
            count += 1

        buf = buf[-200:]

        line_temp.set_data(xs, temps)
        line_hum.set_data(xs, hums)

        ax.relim()
        ax.autoscale_view()

        plt.pause(0.05)