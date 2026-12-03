CC = clang
GCC = gcc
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
	@echo "Компилятор: `$(GCC) --version | head -1`"
	@echo
	@echo "═══ 01-call-stack.c — вызов f(1,2,3,4,5,6,7)"
	@$(CC) -g -O0 01-call-stack.c -o $(BIN)/01-call && ./$(BIN)/01-call
	@echo "═══ GDB: остановка на первой инструкции f — первые шесть аргументов в регистрах"
	@gdb -batch -ex 'set debuginfod enabled off' -ex 'break *f' -ex run -ex 'info registers rdi rsi rdx rcx r8 r9' -ex 'x/16xb $$rsp' $(BIN)/01-call > $(BIN)/gdb-f.log 2>&1
	@sed -n '/Breakpoint 1, f/,$$p' $(BIN)/gdb-f.log
	@echo "═══ GDB: стек вызовов fact(3) — четыре кадра, в каждом свой n"
	@gdb -batch -ex 'set debuginfod enabled off' -ex 'break fact if n == 0' -ex run -ex bt -ex 'print n' -ex 'frame 1' -ex 'print n' $(BIN)/01-call > $(BIN)/gdb-bt.log 2>&1
	@sed -n '/Breakpoint 1, fact/,$$p' $(BIN)/gdb-bt.log
	@echo
	@echo "═══ 02-return-local.c — clang: предупреждение, и печать 42 по счастливой случайности"
	@$(CC) $(FLAGS) 02-return-local.c -o $(BIN)/02-local 2> $(BIN)/local.log; cat $(BIN)/local.log; ./$(BIN)/02-local
	@echo "═══ 02-return-local.c — gcc: тот же код, segfault"
	@$(GCC) $(FLAGS) 02-return-local.c -o $(BIN)/02-local-gcc 2> $(BIN)/local-gcc.log; sed -n '/warning:/,+2p' $(BIN)/local-gcc.log; (./$(BIN)/02-local-gcc; echo "[код выхода $$?]")
	@echo "═══ 02-return-local.c при -O2: компилятор трёт локальную переменную, число мусор"
	@$(CC) $(FLAGS) -O2 02-return-local.c -o $(BIN)/02-local-o2 && ./$(BIN)/02-local-o2
	@echo "═══ 02-return-local.c под AddressSanitizer: stack-use-after-return"
	@$(CC) $(FLAGS) -fsanitize=address 02-return-local.c -o $(BIN)/02-local-asan && (./$(BIN)/02-local-asan > $(BIN)/local-asan.log 2>&1; echo "[код выхода $$?]"; sed -n '1,3p' $(BIN)/local-asan.log)
	@echo
	@echo "═══ 03-varargs.c — n задаёт число чтений, лишние аргументы не читаются"
	@$(CC) $(FLAGS) 03-varargs.c -o $(BIN)/03-va && ./$(BIN)/03-va
	@echo "═══ 03-varargs.c, -DTOO_MANY, clang: чтение за концом списка и double как int"
	@$(CC) $(FLAGS) -DTOO_MANY 03-varargs.c -o $(BIN)/03-va-many && ./$(BIN)/03-va-many
	@echo "═══ 03-varargs.c, -DTOO_MANY, gcc: сумма та же, мусорное чтение другое"
	@$(GCC) $(FLAGS) -DTOO_MANY 03-varargs.c -o $(BIN)/03-va-many-gcc && ./$(BIN)/03-va-many-gcc
	@echo
	@echo "═══ 04-mini-printf.c — mini_printf, vprintf и предупреждения о формате"
	@$(CC) $(FLAGS) 04-mini-printf.c -o $(BIN)/04-mini 2> $(BIN)/mini.log; cat $(BIN)/mini.log; ./$(BIN)/04-mini
	@echo "═══ 04-mini-printf.c с -Werror: сборка останавливается"
	@$(CC) $(FLAGS) -Werror 04-mini-printf.c -o $(BIN)/04-mini-werror 2> $(BIN)/mini-werror.log; sed -n '/error:/,+1p' $(BIN)/mini-werror.log
	@echo
	@echo "═══ 05-declarations.c — чтение от имени, скобки, const, typedef"
	@$(CC) $(FLAGS) 05-declarations.c -o $(BIN)/05-decl && ./$(BIN)/05-decl
	@echo "═══ 05-declarations.c, -DCONST_WRITE: запись через const int * — ошибка компиляции"
	@$(CC) $(FLAGS) -DCONST_WRITE 05-declarations.c -o $(BIN)/05-const 2> $(BIN)/const.log; sed -n '/error:/,+2p' $(BIN)/const.log
	@echo "═══ 05-declarations.c, -DQ_REPOINT: сменить адрес у int *const — ошибка компиляции"
	@$(CC) $(FLAGS) -DQ_REPOINT 05-declarations.c -o $(BIN)/05-repoint 2> $(BIN)/repoint.log; sed -n '/error:/,+2p' $(BIN)/repoint.log
	@echo
	@echo "═══ 06-func-pointers.c — op(7,2), callback, таблица команд, qsort"
	@$(CC) $(FLAGS) 06-func-pointers.c -o $(BIN)/06-fp && ./$(BIN)/06-fp
	@echo "═══ 06-func-pointers.c, -DNULL_CALL: вызов через NULL — segfault"
	@$(CC) $(FLAGS) -DNULL_CALL 06-func-pointers.c -o $(BIN)/06-null && (timeout 2 ./$(BIN)/06-null; echo "[код выхода $$?]")
	@echo
	@echo "═══ Итоги: регистры при входе в функцию, время жизни локального объекта, -Wformat, скобки в объявлениях"
