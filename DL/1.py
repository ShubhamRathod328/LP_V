import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from keras.models import Sequential
from keras.layers import Dense

# Load dataset
df = pd.read_csv("Boston.csv")

# Remove extra columns if present
df.drop(columns=["Unnamed: 15", "Unnamed: 16", "CAT. MEDV"], 
        inplace=True, errors="ignore")

# Input and output
X = df[["LSTAT", "PTRATIO", "RM"]]
y = df["MEDV"]

# Split data
x_train, x_test, y_train, y_test = train_test_split(
    X, y, test_size=0.25, random_state=10
)

# Scale data
scaler = StandardScaler()
x_train = scaler.fit_transform(x_train)
x_test = scaler.transform(x_test)

# Create model
model = Sequential()
model.add(Dense(64, activation="relu", input_shape=(3,)))
model.add(Dense(32, activation="relu"))
model.add(Dense(1))

# Compile model
model.compile(optimizer="adam", loss="mse", metrics=["mae"])

# Train model
model.fit(x_train, y_train, epochs=50, batch_size=8)

# Test model
loss, mae = model.evaluate(x_test, y_test)

print("Mean Squared Error:", loss)
print("Mean Absolute Error:", mae)

# Predict first 5 values
pred = model.predict(x_test[:5])

print("Predicted Prices:", pred.flatten())
print("Actual Prices:", y_test[:5].values)