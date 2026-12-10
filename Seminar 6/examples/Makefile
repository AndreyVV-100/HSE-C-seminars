CC = clang
FLAGS = -Wall -Wextra
BIN = bin

.PHONY: all run clean

all: run clean

clean:
	@rm -rf $(BIN)

$(BIN):
	@mkdir -p $(BIN)

run: | $(BIN)
	@echo "Компилятор: `$(CC) --version | head -1`"
	@echo
	@echo "═══ 01-bytes.c — строка как массив байтов: sizeof против strlen, два начала строки"
	@$(CC) $(FLAGS) 01-bytes.c -o $(BIN)/01-bytes && ./$(BIN)/01-bytes
	@echo
	@echo "═══ 02-literal.c — массив — копия (менять можно), литерал в константной памяти (нельзя)"
	@$(CC) $(FLAGS) 02-literal.c -o $(BIN)/02-literal && ./$(BIN)/02-literal
	@echo "═══ 02-literal.c, -DLITERAL_WRITE: запись в литерал — segfault"
	@$(CC) $(FLAGS) -DLITERAL_WRITE 02-literal.c -o $(BIN)/02-litw && (./$(BIN)/02-litw; echo "[код выхода $$?]")
	@echo
	@echo "═══ 03-input.c — fgets читает строку и хранит перевод строки, scanf читает слово, в конце NULL"
	@$(CC) $(FLAGS) 03-input.c -o $(BIN)/03-input && printf 'hello world\n42' | ./$(BIN)/03-input
	@echo
	@echo "═══ 04-overflow.c — scanf(\"%s\") без ограничения ширины: при включённом ASLR адрес magic меняется от запуска к запуску"
	@$(CC) -O0 -fno-stack-protector $(FLAGS) 04-overflow.c -o $(BIN)/04-overflow
	@./$(BIN)/04-overflow < /dev/null
	@./$(BIN)/04-overflow < /dev/null
	@echo "═══ 04-overflow.c — ASLR выключен (setarch -R): адрес неизменен"
	@setarch $(shell uname -m) -R ./$(BIN)/04-overflow < /dev/null
	@echo "═══ 04-overflow.c — атака: слово 'A'×16 + байты адреса magic (зашиты под setarch -R) затирают адрес возврата — исполняется magic"
	@printf 'AAAAAAAAAAAAAAAA\160\121\125\125\125\125\000\000' | setarch $(shell uname -m) -R ./$(BIN)/04-overflow
	@echo "═══ 04-overflow.c — тот же scanf, но мусор 'A' вместо адреса: возврат на 0x4141414141 — segfault (stdbuf -o0: вывод виден до падения)"
	@(printf '%064d' 0 | tr 0 A | stdbuf -o0 ./$(BIN)/04-overflow; echo "[код выхода $$?]")
	@echo
	@echo "═══ 05-compare-search.c — strcmp, strchr, strstr: NULL при отсутствии"
	@$(CC) $(FLAGS) 05-compare-search.c -o $(BIN)/05-cmp && ./$(BIN)/05-cmp
	@echo
	@echo "═══ 06-copy.c — strcpy, strcat и ограниченные варианты strncpy, strncat, strnlen"
	@$(CC) $(FLAGS) 06-copy.c -o $(BIN)/06-copy && ./$(BIN)/06-copy
	@echo
	@echo "═══ 07-args.c — argc и argv; кавычки группируют слова в один аргумент"
	@$(CC) $(FLAGS) 07-args.c -o $(BIN)/07-args
	@./$(BIN)/07-args hello.c -o hello
	@echo "--- с кавычками ---"
	@./$(BIN)/07-args "hello world.c"
	@echo
	@echo "═══ Итоги: ноль-терминатор, sizeof против strlen, литералы, чтение строк, перехват возврата, strcmp, поиск, копирование, argc/argv"
