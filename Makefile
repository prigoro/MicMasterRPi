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
CXXFLAGS        ?= -O3 -g0 -I$(LVGL_DIR)/ -I/path/to/headers $(WARNINGS) -std=c++17  # Флаги для C++
CXXFLAGS 		+= -I/ihor/local/include

LDFLAGS         ?= -lm
# LDFLAGS 		+= -lbcm_host
LDFLAGS 		+= -L/opt/vc/lib -lbcm_host -lbcm2835

# LDFLAGS         ?= -lm -L/opt/vc/lib -lbcm_host -lwiringPi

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
GUISRC_T1       = ./gui/gui_type1.cpp 
WS281X_SRC      = ./rpi_ws281x/ws2811.c  
WS281X_mailbox_SRC  = ./rpi_ws281x/mailbox.c 
WS281X_pwm_SRC      = ./rpi_ws281x/pwm.c 
WS281X_dma_SRC      = ./rpi_ws281x/dma.c 
WS281X_rpihw_SRC    = ./rpi_ws281x/rpihw.c 
WS281X_pcm_SRC      = ./rpi_ws281x/pcm.c 

UTILS_LOGING_SRC    = ./utils/loging.cpp 
UTILS_LEDDRV_SRC    = ./utils/Led_driver.cpp 
UTILS_AS5600DRV_SRC    = ./utils/as5600_driver.cpp 

SCR_PROJECTS_SRC    = ./gui/scr_projects.cpp 




include $(LVGL_DIR)/lvgl/lvgl.mk

# Cписки для C и C++ исходников
C_LYBS        = $(WS281X_SRC) $(WS281X_mailbox_SRC) $(WS281X_pwm_SRC) $(WS281X_dma_SRC) $(WS281X_rpihw_SRC) $(WS281X_pcm_SRC)
CPP_SRCS        = $(MAINSRC) $(DRIVERSRC) $(GUISRC) $(GUISRC_T1) $(UTILS_LEDDRV_SRC) $(UTILS_AS5600DRV_SRC) $(UTILS_LOGING_SRC) $(SCR_PROJECTS_SRC)

OBJEXT          ?= .o

# Создаем списки объектных файлов с правильными путями
C_LYBS_OBJS  	= $(addprefix $(BUILD_OBJ_DIR)/, $(C_LYBS:.c=$(OBJEXT)))
COBJS           = $(addprefix $(BUILD_OBJ_DIR)/, $(CSRCS:.c=$(OBJEXT)))
CPP_OBJS        = $(addprefix $(BUILD_OBJ_DIR)/, $(CPP_SRCS:.cpp=$(OBJEXT)))
WS281X_OBJS     = $(BUILD_OBJ_DIR)/ws2811.o
# WS281X_mailbox_OBJS     = $(BUILD_OBJ_DIR)/mailbox.o


# OBJS            = $(COBJS) $(CPP_OBJS)
OBJS            = $(COBJS) $(CPP_OBJS) $(C_LYBS_OBJS) 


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
