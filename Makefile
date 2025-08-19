# --- Variables ---
CXX = g++
CXXFLAGS = -Wall -std=c++17
LDFLAGS = -lreadline
SRC_DIR = src

SOURCES = main.cpp \
          $(SRC_DIR)/Shell.cpp \
          $(SRC_DIR)/Executor.cpp \
          $(SRC_DIR)/Builtins.cpp

TARGET = myshell

# --- Default Target ---
all: $(TARGET)

# --- Build Target ---
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

# --- Clean Target ---
clean:
	rm -f $(TARGET)
