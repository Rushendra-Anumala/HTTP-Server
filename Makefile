CXX = g++
CXXFLAGS = -std=c++17
OBJ_DIR = obj

# Targets
TARGETS = server browser

# Source files
SERVER_SRCS = server.cpp server_utils.cpp
BROWSER_SRCS = browser.cpp browser_utils.cpp

# Object files
SERVER_OBJS = $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(SERVER_SRCS))
BROWSER_OBJS = $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(BROWSER_SRCS))

# Default: build everything
all: $(TARGETS)

# Build server
server: $(SERVER_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Build browser
browser: $(BROWSER_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile rule
$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create obj dir
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Clean everything
clean:
	rm -rf $(OBJ_DIR) $(TARGETS)

.PHONY: all clean server browser
