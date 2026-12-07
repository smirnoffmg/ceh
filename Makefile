CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -g -Icommon

# 09 и 10 тестируют логику через внедрённую функцию (seam), не линкуются с
# libpcap/libnet — граница системы замокана указателем на функцию, не
# реальной библиотекой. Если добавите в эти папки свой файл с реальной
# проводкой на libpcap/libnet (см. README каждой задачи), пропишите для него
# свои флаги здесь же.
LIBS_09 :=
LIBS_10 :=
LIBS_15 :=

BIN_DIR := /tmp/ceh-practices-bin

.PHONY: test-% build-% run-% clean list

list:
	@ls -1 | grep -E '^[0-9]{2}-' | sort

# test-NN-name: собрать <dir>/*.c и сразу прогнать — красный стаб падает
# через TODO()/abort(), зелёный — печатает --- TestXxx и выходит 0.
test-%:
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(LIBS_$(firstword $(subst -, ,$*))) $*/*.c -o $(BIN_DIR)/$*
	$(BIN_DIR)/$*

clean:
	rm -rf $(BIN_DIR)
