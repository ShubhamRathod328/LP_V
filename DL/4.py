import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from sklearn.preprocessing import MinMaxScaler
from tensorflow.keras.models import Sequential
from tensorflow.keras.layers import Dense, SimpleRNN, Dropout

# Load dataset
train_df = pd.read_csv("Google_Stock_Price_Train.csv")
test_df = pd.read_csv("Google_Stock_Price_Test.csv")

# Use Open price column
train_data = train_df[["Open"]].values

# Scale data between 0 and 1
scaler = MinMaxScaler()
train_scaled = scaler.fit_transform(train_data)

# Create training data using previous 60 days
x_train = []
y_train = []

for i in range(60, len(train_scaled)):
    x_train.append(train_scaled[i-60:i, 0])
    y_train.append(train_scaled[i, 0])

x_train = np.array(x_train)
y_train = np.array(y_train)

# Reshape for RNN
x_train = x_train.reshape(x_train.shape[0], x_train.shape[1], 1)

# Build RNN model
model = Sequential()
model.add(SimpleRNN(50, activation="tanh", return_sequences=True, input_shape=(60, 1)))
model.add(Dropout(0.2))
model.add(SimpleRNN(50, activation="tanh"))
model.add(Dropout(0.2))
model.add(Dense(1))

# Compile model
model.compile(optimizer="adam", loss="mse")

# Train model
model.fit(x_train, y_train, epochs=50, batch_size=32)

# Prepare test data
total_data = pd.concat((train_df["Open"], test_df["Open"]), axis=0)

test_input = total_data[len(total_data) - len(test_df) - 60:].values
test_input = test_input.reshape(-1, 1)
test_scaled = scaler.transform(test_input)

x_test = []

for i in range(60, len(test_scaled)):
    x_test.append(test_scaled[i-60:i, 0])

x_test = np.array(x_test)
x_test = x_test.reshape(x_test.shape[0], x_test.shape[1], 1)

# Predict stock price
predicted_price = model.predict(x_test)
predicted_price = scaler.inverse_transform(predicted_price)

# Actual stock price
actual_price = test_df[["Open"]].values

# Plot result
plt.plot(actual_price, color="red", label="Actual Google Stock Price")
plt.plot(predicted_price, color="blue", label="Predicted Google Stock Price")
plt.title("Google Stock Price Prediction using RNN")
plt.xlabel("Time")
plt.ylabel("Stock Price")
plt.legend()
plt.show()