CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -g
# Флаги для FLTK (получаем через fltk-config)
FLTK_CXXFLAGS := $(shell fltk-config --cxxflags)
FLTK_LDFLAGS  := $(shell fltk-config --ldflags)

PQXX_CXXFLAGS := $(shell pkg-config --cflags libpqxx 2>/dev/null || echo "")
PQXX_LDFLAGS  := $(shell pkg-config --libs libpqxx 2>/dev/null || echo "-lpqxx -lpq")

SRC_DIR   := src
BUILD_DIR := build
BIN       := bakery_app

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean run

all: $(BIN)

$(BIN): $(OBJS)
	@echo "Линковка $@"
	$(CXX) $(OBJS) -o $@ $(FLTK_LDFLAGS) $(PQXX_LDFLAGS) -lpthread

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "Компиляция $<"
	$(CXX) $(CXXFLAGS) $(FLTK_CXXFLAGS) $(PQXX_CXXFLAGS) -I$(SRC_DIR) -MMD -MP -c $< -o $@

-include $(DEPS)

run: $(BIN)
	./$(BIN)

clean:
	@echo "Очистка"
	rm -rf $(BUILD_DIR) $(BIN)

help:
	@echo "Доступные цели:"
	@echo "  make        - собрать проект"
	@echo "  make run    - собрать и запустить"
	@echo "  make clean  - удалить артефакты сборки"
