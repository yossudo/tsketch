"""
ComfortAI - Training example

Temperature and humidity are used to train
a small neural network.

Network:
    Input  : 2  (temperature, humidity)
    Hidden : 4
    Output : 1  (class 0 / class 1)

The trained parameters can be copied to
ComfortAI.cpp for inference on T-Sketch.
"""

import numpy as np

from sklearn.neural_network import MLPClassifier
from sklearn.preprocessing import StandardScaler


# ---------------------------------------------------------
# Training data
# ---------------------------------------------------------

# [temperature, humidity]
X = np.array([
    [18, 30],
    [18, 50],
    [18, 70],

    [22, 30],
    [22, 50],
    [22, 70],

    [26, 30],
    [26, 50],
    [26, 70],

    [30, 30],
    [30, 50],
    [30, 70],
], dtype=float)


# 1 = comfortable
# 0 = not comfortable
y = np.array([
    0, 0, 0,
    0, 1, 0,
    0, 1, 0,
    0, 0, 0,
])


# ---------------------------------------------------------
# Scaling
# ---------------------------------------------------------

scaler = StandardScaler()

X_scaled = scaler.fit_transform(X)


# ---------------------------------------------------------
# Training
# ---------------------------------------------------------

model = MLPClassifier(
    hidden_layer_sizes=(4,),
    activation="tanh",
    solver="lbfgs",
    random_state=1,
    max_iter=10000,
)

model.fit(X_scaled, y)


# ---------------------------------------------------------
# Check training data
# ---------------------------------------------------------

prediction = model.predict(X_scaled)
probability = model.predict_proba(X_scaled)


print("=== TRAINING DATA RESULT ===")

correct = 0

for data, answer, pred, prob in zip(
        X, y, prediction, probability):

    result = "OK" if answer == pred else "NG"

    if answer == pred:
        correct += 1

    print(
        "temp =",
        int(data[0]),
        "hum =",
        int(data[1]),
        "answer =",
        answer,
        "predict =",
        pred,
        "prob =",
        round(prob[1], 3),
        result
    )


print()

print(
    "correct =",
    correct,
    "/",
    len(X)
)

print(
    "accuracy =",
    correct / len(X)
)


# ---------------------------------------------------------
# Model parameters
# ---------------------------------------------------------

print()
print("=== NETWORK ===")

print("layers =", model.n_layers_)

print("weights:")

for i, weight in enumerate(model.coefs_):
    print("layer", i)
    print(weight)

print()
print("biases:")

for i, bias in enumerate(model.intercepts_):
    print("layer", i)
    print(bias)


# ---------------------------------------------------------
# StandardScaler parameters
# ---------------------------------------------------------

print()
print("=== SCALER ===")

print("mean  =", scaler.mean_)
print("scale =", scaler.scale_)


# ---------------------------------------------------------
# Unknown data
# ---------------------------------------------------------

test_data = np.array([
    [20, 50],
    [24, 50],
    [28, 50],
], dtype=float)

test_scaled = scaler.transform(test_data)

test_prediction = model.predict(test_scaled)


print()
print("=== UNKNOWN DATA ===")

for data, pred in zip(
        test_data,
        test_prediction):

    print(
        "temp =",
        int(data[0]),
        "hum =",
        int(data[1]),
        "predict =",
        pred
    )