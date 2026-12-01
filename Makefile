CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
endif

BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj
TEST_DIR := $(BUILD_DIR)/tests

TARGET := $(BUILD_DIR)/MiniComp.exe

MAIN_SOURCE := src/main.cpp
SOURCES := \
	src/lexer/lexer.cpp \
	src/parser/parser.cpp \
	src/ast/ast_printer.cpp \
	src/ast/assignment_node.cpp \
	src/ast/binary_expression_node.cpp \
	src/ast/block_node.cpp \
	src/ast/identifier_node.cpp \
	src/ast/if_node.cpp \
	src/ast/number_node.cpp \
	src/ast/program_node.cpp \
	src/ast/read_node.cpp \
	src/ast/relational_expression_node.cpp \
	src/ast/while_node.cpp \
	src/ast/write_node.cpp \
	src/interpreter/interpreter.cpp

MAIN_OBJECT := $(OBJ_DIR)/main.o
OBJECTS := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))
TEST_SOURCES := $(wildcard tests/*.cpp tests/ast/*.cpp tests/interpreter/*.cpp)
TEST_TARGETS := $(patsubst tests/%.cpp,$(TEST_DIR)/%.exe,$(TEST_SOURCES))
GENERATED_FILES := $(TARGET) $(MAIN_OBJECT) $(OBJECTS) $(TEST_TARGETS)

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(MAIN_OBJECT) $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(MAIN_OBJECT): $(MAIN_SOURCE)
	@if not exist "$(subst /,\,$(OBJ_DIR))" mkdir "$(subst /,\,$(OBJ_DIR))"
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: src/%.cpp
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_DIR)/%.exe: tests/%.cpp $(OBJECTS)
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) $< $(OBJECTS) -o $@

test: $(TARGET) $(TEST_TARGETS) tests/cli/run_cli_tests.ps1
	@$(foreach test,$(TEST_TARGETS),echo Running $(test) && "$(subst /,\,$(test))" && )powershell -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "tests\cli\run_cli_tests.ps1" -Executable "$(subst /,\,$(TARGET))" && echo Test suite passed.

clean:
	@if exist "build\MiniComp.exe" del /q "build\MiniComp.exe"
	@if exist "build\obj\main.o" del /q "build\obj\main.o"
	@if exist "build\obj\lexer\lexer.o" del /q "build\obj\lexer\lexer.o"
	@if exist "build\obj\parser\parser.o" del /q "build\obj\parser\parser.o"
	@if exist "build\obj\ast\ast_printer.o" del /q "build\obj\ast\ast_printer.o"
	@if exist "build\obj\ast\assignment_node.o" del /q "build\obj\ast\assignment_node.o"
	@if exist "build\obj\ast\binary_expression_node.o" del /q "build\obj\ast\binary_expression_node.o"
	@if exist "build\obj\ast\block_node.o" del /q "build\obj\ast\block_node.o"
	@if exist "build\obj\ast\identifier_node.o" del /q "build\obj\ast\identifier_node.o"
	@if exist "build\obj\ast\if_node.o" del /q "build\obj\ast\if_node.o"
	@if exist "build\obj\ast\number_node.o" del /q "build\obj\ast\number_node.o"
	@if exist "build\obj\ast\program_node.o" del /q "build\obj\ast\program_node.o"
	@if exist "build\obj\ast\read_node.o" del /q "build\obj\ast\read_node.o"
	@if exist "build\obj\ast\relational_expression_node.o" del /q "build\obj\ast\relational_expression_node.o"
	@if exist "build\obj\ast\while_node.o" del /q "build\obj\ast\while_node.o"
	@if exist "build\obj\ast\write_node.o" del /q "build\obj\ast\write_node.o"
	@if exist "build\obj\interpreter\interpreter.o" del /q "build\obj\interpreter\interpreter.o"
	@if exist "build\tests\lexer_edge_cases_test.exe" del /q "build\tests\lexer_edge_cases_test.exe"
	@if exist "build\tests\lexer_errors_test.exe" del /q "build\tests\lexer_errors_test.exe"
	@if exist "build\tests\lexer_ignored_test.exe" del /q "build\tests\lexer_ignored_test.exe"
	@if exist "build\tests\lexer_operators_test.exe" del /q "build\tests\lexer_operators_test.exe"
	@if exist "build\tests\lexer_positions_test.exe" del /q "build\tests\lexer_positions_test.exe"
	@if exist "build\tests\lexer_test.exe" del /q "build\tests\lexer_test.exe"
	@if exist "build\tests\parser_arithmetic_expression_test.exe" del /q "build\tests\parser_arithmetic_expression_test.exe"
	@if exist "build\tests\parser_assignment_test.exe" del /q "build\tests\parser_assignment_test.exe"
	@if exist "build\tests\parser_ast_assignment_test.exe" del /q "build\tests\parser_ast_assignment_test.exe"
	@if exist "build\tests\parser_ast_binary_expression_test.exe" del /q "build\tests\parser_ast_binary_expression_test.exe"
	@if exist "build\tests\parser_ast_if_statement_test.exe" del /q "build\tests\parser_ast_if_statement_test.exe"
	@if exist "build\tests\parser_ast_io_test.exe" del /q "build\tests\parser_ast_io_test.exe"
	@if exist "build\tests\parser_ast_nested_statement_test.exe" del /q "build\tests\parser_ast_nested_statement_test.exe"
	@if exist "build\tests\parser_ast_program_test.exe" del /q "build\tests\parser_ast_program_test.exe"
	@if exist "build\tests\parser_ast_while_statement_test.exe" del /q "build\tests\parser_ast_while_statement_test.exe"
	@if exist "build\tests\parser_conditional_test.exe" del /q "build\tests\parser_conditional_test.exe"
	@if exist "build\tests\parser_conditional_without_else_test.exe" del /q "build\tests\parser_conditional_without_else_test.exe"
	@if exist "build\tests\parser_empty_block_test.exe" del /q "build\tests\parser_empty_block_test.exe"
	@if exist "build\tests\parser_empty_command_test.exe" del /q "build\tests\parser_empty_command_test.exe"
	@if exist "build\tests\parser_full_program_test.exe" del /q "build\tests\parser_full_program_test.exe"
	@if exist "build\tests\parser_invalid_assignment_test.exe" del /q "build\tests\parser_invalid_assignment_test.exe"
	@if exist "build\tests\parser_invalid_control_test.exe" del /q "build\tests\parser_invalid_control_test.exe"
	@if exist "build\tests\parser_invalid_delimiters_test.exe" del /q "build\tests\parser_invalid_delimiters_test.exe"
	@if exist "build\tests\parser_invalid_io_test.exe" del /q "build\tests\parser_invalid_io_test.exe"
	@if exist "build\tests\parser_invalid_relational_expression_test.exe" del /q "build\tests\parser_invalid_relational_expression_test.exe"
	@if exist "build\tests\parser_invalid_syntax_test.exe" del /q "build\tests\parser_invalid_syntax_test.exe"
	@if exist "build\tests\parser_io_test.exe" del /q "build\tests\parser_io_test.exe"
	@if exist "build\tests\parser_missing_final_dot_test.exe" del /q "build\tests\parser_missing_final_dot_test.exe"
	@if exist "build\tests\parser_nested_blocks_test.exe" del /q "build\tests\parser_nested_blocks_test.exe"
	@if exist "build\tests\parser_optional_final_semicolon_test.exe" del /q "build\tests\parser_optional_final_semicolon_test.exe"
	@if exist "build\tests\parser_relational_operators_test.exe" del /q "build\tests\parser_relational_operators_test.exe"
	@if exist "build\tests\parser_test.exe" del /q "build\tests\parser_test.exe"
	@if exist "build\tests\parser_while_test.exe" del /q "build\tests\parser_while_test.exe"
	@if exist "build\tests\ast\assignment_node_test.exe" del /q "build\tests\ast\assignment_node_test.exe"
	@if exist "build\tests\ast\ast_printer_test.exe" del /q "build\tests\ast\ast_printer_test.exe"
	@if exist "build\tests\ast\ast_printer_empty_nodes_test.exe" del /q "build\tests\ast\ast_printer_empty_nodes_test.exe"
	@if exist "build\tests\ast\binary_expression_node_test.exe" del /q "build\tests\ast\binary_expression_node_test.exe"
	@if exist "build\tests\ast\block_node_test.exe" del /q "build\tests\ast\block_node_test.exe"
	@if exist "build\tests\ast\identifier_node_test.exe" del /q "build\tests\ast\identifier_node_test.exe"
	@if exist "build\tests\ast\if_node_test.exe" del /q "build\tests\ast\if_node_test.exe"
	@if exist "build\tests\ast\number_node_test.exe" del /q "build\tests\ast\number_node_test.exe"
	@if exist "build\tests\ast\program_node_test.exe" del /q "build\tests\ast\program_node_test.exe"
	@if exist "build\tests\ast\read_node_test.exe" del /q "build\tests\ast\read_node_test.exe"
	@if exist "build\tests\ast\relational_expression_node_test.exe" del /q "build\tests\ast\relational_expression_node_test.exe"
	@if exist "build\tests\ast\while_node_test.exe" del /q "build\tests\ast\while_node_test.exe"
	@if exist "build\tests\ast\write_node_test.exe" del /q "build\tests\ast\write_node_test.exe"
	@if exist "build\tests\interpreter\interpreter_arithmetic_test.exe" del /q "build\tests\interpreter\interpreter_arithmetic_test.exe"
	@if exist "build\tests\interpreter\interpreter_addition_test.exe" del /q "build\tests\interpreter\interpreter_addition_test.exe"
	@if exist "build\tests\interpreter\interpreter_assignment_test.exe" del /q "build\tests\interpreter\interpreter_assignment_test.exe"
	@if exist "build\tests\interpreter\interpreter_division_by_zero_test.exe" del /q "build\tests\interpreter\interpreter_division_by_zero_test.exe"
	@if exist "build\tests\interpreter\interpreter_input_error_test.exe" del /q "build\tests\interpreter\interpreter_input_error_test.exe"
	@if exist "build\tests\interpreter\interpreter_multiplication_test.exe" del /q "build\tests\interpreter\interpreter_multiplication_test.exe"
	@if exist "build\tests\interpreter\interpreter_negative_result_test.exe" del /q "build\tests\interpreter\interpreter_negative_result_test.exe"
	@if exist "build\tests\interpreter\interpreter_read_test.exe" del /q "build\tests\interpreter\interpreter_read_test.exe"
	@if exist "build\tests\interpreter\interpreter_relational_test.exe" del /q "build\tests\interpreter\interpreter_relational_test.exe"
	@if exist "build\tests\interpreter\interpreter_symbol_limit_test.exe" del /q "build\tests\interpreter\interpreter_symbol_limit_test.exe"
	@if exist "build\tests\interpreter\interpreter_trace_test.exe" del /q "build\tests\interpreter\interpreter_trace_test.exe"
	@if exist "build\tests\interpreter\interpreter_value_overflow_test.exe" del /q "build\tests\interpreter\interpreter_value_overflow_test.exe"
	@if exist "build\tests\interpreter\interpreter_subtraction_test.exe" del /q "build\tests\interpreter\interpreter_subtraction_test.exe"
	@if exist "build\tests\interpreter\interpreter_while_test.exe" del /q "build\tests\interpreter\interpreter_while_test.exe"
	@if exist "build\tests\interpreter\interpreter_write_test.exe" del /q "build\tests\interpreter\interpreter_write_test.exe"
