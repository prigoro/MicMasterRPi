CC              ?= gcc
CXX             ?= g++  # Используем g++ для C++
LVGL_DIR_NAME   ?= lvgl
LVGL_DIR        ?= .

WARNINGS        := -Wall -Wshadow -Wundef -Wmissing-prototypes -Wno-discarded-qualifiers -Wextra -Wno-unused-function -Wno-error=strict-prototypes -Wpointer-arith \
                   -fno-strict-aliasing -Wno-error=cpp -Wuninitialized -Wmaybe-uninitialized -Wno-unused-parameter -Wno-missing-field-initializers -Wtype-limits \
                   -Wsizeof-pointer-memaccess -Wno-format-nonliteral -Wno-cast-qual -Wunreachable-code -Wno-switch-default -Wreturn-type -Wmultichar -Wformat-security \
                   -Wno-ignored-qualifiers -Wno-error=pedantic -Wno-sign-compare -Wno-error=missing-prototypes -Wdouble-promotion -Wclobbered -Wdeprecated -Wempty-body \
                   -Wshift-negative-value -Wstack-usage=2048 -Wno-unused-value
CFLAGS          ?= -O3 -g0 -I$(LVGL_DIR)/ -I/path/to/headers $(WARNINGS) -std=gnu99  # Флаги для C
CXXFLAGS        ?= -O3 -g0 -I$(LVGL_DIR)/ -I/path/to/headers $(WARNINGS) -std=c++11  # Флаги для C++

LDFLAGS         ?= -lm
BIN             = main
BUILD_DIR       = ./build
BUILD_OBJ_DIR   = $(BUILD_DIR)/obj
BUILD_BIN_DIR   = $(BUILD_DIR)/bin

prefix          ?= /usr
bindir          ?= $(prefix)/bin

# Collect the files to compile
MAINSRC         = ./main.cpp
DRIVERSRC       = ./utils/board_init.cpp
GUISRC          = ./gui/gui.cpp 

include $(LVGL_DIR)/lvgl/lvgl.mk

# Cписки для C и C++ исходников
CPP_SRCS        = $(MAINSRC) $(DRIVERSRC) $(GUISRC)

OBJEXT          ?= .o

# Создаем списки объектных файлов с правильными путями
COBJS           = $(addprefix $(BUILD_OBJ_DIR)/, $(CSRCS:.c=$(OBJEXT)))
CPP_OBJS        = $(addprefix $(BUILD_OBJ_DIR)/, $(CPP_SRCS:.cpp=$(OBJEXT)))

OBJS            = $(COBJS) $(CPP_OBJS)

# Правила компиляции для C и C++ файлов
$(BUILD_OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "CC $<"

$(BUILD_OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "CXX $<"

# Правило для компиляции S файлов (ассемблер)
$(BUILD_OBJ_DIR)/%.o: %.S
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "CC $<"

# Цель для сборки
default: $(OBJS)
	@mkdir -p $(BUILD_BIN_DIR)
	$(CXX) -o $(BUILD_BIN_DIR)/$(BIN) $(OBJS) $(LDFLAGS)
	@echo "Build completed."

clean: 
	rm -rf $(BUILD_DIR)

install:
	install -d $(DESTDIR)$(bindir)
	install $(BUILD_BIN_DIR)/$(BIN) $(DESTDIR)$(bindir)

uninstall:
	$(RM) -r $(addprefix $(DESTDIR)$(bindir)/,$(BIN))
