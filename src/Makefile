#   Makefile C-Menu - A User Interface Toolkit
#   Copyright © Bill Waller 2025, 2026
#   MIT License
#   billxwaller@gmail.com
#   7t5x0xbwlf
#
PREFIX=$(HOME)/menuapp
# BUILD_TYPE=Release
BUILD_TYPE=Debug
# UI?=-DNCURSES_UI
# UI?=-DNOTCURSES_UI
include UI.mk
include Prefix.mk
# EXP1=""
# EXP2=""
DEBUG_FLAGS=
# = -fsanitize=bounds
# -fsanitize=address
# CC_EXTRA=-fsanitize=thread
DISPLAY_MANIFEST=0
# UI backend selection:
#   NCURSES_UI    — UALUI with ncurses backend (default)
#   NOTCURSES_UI  — UALUI with notcurses backend (src/ui/)
ifeq ($(BUILD_TYPE), Release)
	CFLAGS=-O3 -s -fPIC -pthread $(UI)
	LINKOPT= -pthread -s
#	EXTRA_CFLAGS=-flto
else
#  	-DDEBUG_COLOR
#	-DDEBUG_RESIZE -DDEBUG_LOG -DDEBUG_LAYOUT
#	DEBUG_FLAGS= -DDEBUG_IMMED_UI
	CFLAGS:=-O0 -g3 -fPIC $(DEBUG_FLAGS) -pthread -fno-omit-frame-pointer \
		-rdynamic $(UI)
	LINKOPT= -g3 -fno-omit-frame-pointer -rdynamic -pthread
endif
INCLUDE_DIRS:=-I./include -I./ui
CFLAGS+=$(INCLUDE_DIRS)

ifeq ($(UI), -DNOTCURSES_UI)
	PACKAGES= notcurses
else
	PACKAGES= panelw ncursesw
endif

CFLAGS+=$(shell pkg-config --cflags $(PACKAGES))
CFLAGS+=-march=native -Wall -Wextra -Wshadow -Wpointer-arith -Wstrict-prototypes \
	-Wmissing-prototypes -Wmissing-declarations -Werror -Wno-unused-parameter \
	-Wno-unused-function -Wno-unused-variable -Wno-unused-result \
	-Wno-unused-but-set-variable -Wno-unused-label -Wno-unused-value  \
	-Wno-unused-const-variable -Wno-unused-macros
MAJOR=0
MINOR=2
PATCH=9
VERSION:=$(MAJOR).$(MINOR).$(PATCH)
SYSDATE:=$(shell date -u +"%Y-%m-%dT%H:%M:%SZ")
LIB_DIR:=/usr/lib64
LIB_SHARED:=libcm.so
LIB_STATIC:=libcm.a
INSTALL_LIB_DIR:=$(PREFIX)/lib64
BUILD_DIR:=$(CURDIR)
INSTALL_BIN_DIR:=$(PREFIX)/bin
INSTALL_MAN_DIR:=$(PREFIX)/share/man/man1
RPATH:=./:$(INSTALL_LIB_DIR):$(LIB_DIR)
PAM_DIR:=/etc/pam.d
CX:=-std=gnu2y
CC:=gcc $(CX) $(INCLUDE_DIRS)

BINEXES:=menu form pick view ckeys whence rsh rsh_static rsh_pam \
		 iloan amort enterchr enterstr lf stripansi detach timer

ifeq ($(UI), -DNOTCURSES_UI)
 	BINEXES+=ui/ui_hello ui/ui_visual ui/ui_conformance_notcurses
else
 	BINEXES+=ui/ui_hello ui/ui_visual ui/ui_conformance_ncurses
endif

MANPAGES:=cmenu.1.gz form.1.gz pick.1.gz view.1.gz lf.1.gz rsh.1.gz \
		  detach.1.gz timer.1.gz whence.1.gz merge_ls_colors.1.gz

OTHER:=CMenu.conf

LIB_SRCS=futil.c scriou.c exec.c sig.c
ifeq ($(UI), -DNCURSESL_UI)
	LIB_SRCS+=ui/ui_ncurses.c ui/ui_ncurses_display.c ui/ui_ncurses_input.c \
		ui/ui_common.c ui/ui_layout.c
endif
ifeq ($(UI), -DNOTCURSES_UI)
	LIB_SRCS+=ui/ui_notcurses.c ui/ui_notcurses_display.c ui/ui_notcurses_input.c \
		ui/ui_common.c ui/ui_layout.c
endif
LIB_OBJS = $(LIB_SRCS:.c=.o)

COMMON_HDRS:=include/cm.h include/menu.h \
	include/form.h include/pick.h include/view.h include/version.h \
	include/version.h.in
COMMON_SRCS:=menu_engine.c parse_menu_desc.c curskeys.c \
	fields.c cm_fields.c form_engine.c init.c init_view.c mem.c \
	pick_engine.c popups.c view_engine.c
ifeq ($(UI), -DNCURSES_UI)
	NCURSES_HDRS+=include/ui_backend.h ui/ui_ncurses_internal.h \
				 ui/ui_ncurses_compat.h
	NCURSES_SRCS+=ui/ui_ncurses.c ui/ui_ncurses_display.c ui/ui_ncurses_input.c \
		ui/ui_common.c ui/ui_layout.c
	COMMON_HDRS+=$(NCURSES_HDRS)
	COMMON_SRCS+=$(NCURSES_SRCS)
	CFLAGS+=-DNCURSES_UI
endif
ifeq ($(UI), -DNOTCURSES_UI)
	NOTCURSES_HDRS+=include/ui_backend.h ui/ui_notcurses_internal.h \
				 ui/ui_ncurses_compat.h
	NOTCURSES_SRCS+=ui/ui_notcurses.c ui/ui_notcurses_display.c \
		ui/ui_notcurses_input.c ui/ui_common.c ui/ui_layout.c
	COMMON_HDRS+=$(NOTCURSES_HDRS)
	COMMON_SRCS+=$(NOTCURSES_SRCS)
	CFLAGS+=-DNOTCURSES_UI
	NCLIBS:=-ltinfo
endif
CC+=$(CFLAGS)
COMMON_OBJS=$(COMMON_SRCS:.c=.o)
LDFLAGS:=$(LINKOPT) -L. -lcm -lm $(shell pkg-config --libs $(PACKAGES)) \
		 $(NCLIBS) -Wl,-rpath,$(RPATH)
SHARED_LDFLAGS:=
# -Wl,-ffunction-sections \
#		-Wl,-fdata-sections \
#		-Wl,--gc-sections
# -Wl,-Map=output.map

.PHONY: all config help install man install_man clean uninstall helgrind valgrind

all:	$(LIB_SHARED) $(LIB_STATIC) $(BINEXES) man CMenu.conf
	@echo Make Complete

config:
	@echo ------------------------------------------------------
	@echo "     Build Date $(SYSDATE)"
	@echo "     Build Type $(BUILD_TYPE)"
	@echo "             UI $(UI)"
	@echo "         PREFIX $(PREFIX)"
	@echo "      BUILD_DIR $(BUILD_DIR)"
	@echo "        VERSION $(VERSION)"
	@echo "             CC $(CC)"
	@echo "             CX $(CX)"
	@echo "         CFLAGS $(CFLAGS)"
	@echo "        LDFLAGS $(LDFLAGS)"
	@echo "        LINKOPT $(LINKOPT)"
	@echo "          RPATH $(RPATH)"
	@echo "     LIB_SHARED $(LIB_SHARED)"
	@echo "     LIB_STATIC $(LIB_STATIC)"
	@echo "INSTALL_LIB_DIR $(INSTALL_LIB_DIR)"
	@echo "   INCLUDE_DIRS $(INCLUDE_DIRS)"
	@echo "INSTALL_BIN_DIR $(INSTALL_BIN_DIR)"
	@echo "INSTALL_MAN_DIR $(INSTALL_MAN_DIR)"
	@echo "        LIB_DIR $(LIB_DIR)"
	@echo "        PAM_DIR $(PAM_DIR)"
	@echo "        BINEXES $(BINEXES)"
	@echo "       PACKAGES $(PACKAGES)"
	@echo "    COMMON_HDRS $(COMMON_HDRS)"
	@echo "    COMMON_SRCS $(COMMON_SRCS)"
	@echo "    COMMON_OBJS $(COMMON_OBJS)"
	@echo "        UI_OBJS $(UI_OBJS)"

help:
	@echo "Available targets:"
	@echo "  config        - Display Configuration"
	@echo "  all           - Build the library and all binaries"
	@echo "  install       - Install binaries, libraries, and headers"
	@echo "  man           - Build Manual Pages"
	@echo "  install_man   - Install Manual Pages"
	@echo "  clean         - Remove build artifacts"
	@echo "  uninstall     - Remove installed binaries and libraries"
	@echo "  manifest      - Display manifest of installed files"
	@echo "  valgrind      - run valgrind on selected executable"
	@echo "  helgrind      - run helgrind on selected executable"

menu:	menu.c $(COMMON_OBJS) $(COMMON_HDRS) $(LIB_SHARED)
	$(CC) $(COMMON_OBJS) menu.c -o $@ $(LDFLAGS)

ui/ui_conformance_notcurses:
	$(CC) ui/ui_conformance_test.c $(NOTCURSES_SRCS) \
	   	init.o mem.o curskeys.o $(LDFLAGS) -lcm -o ui/ui_conformance_notcurses
	@echo "Run ./ui_conformance_notcurses from a terminal to execute the test"

ui/ui_conformance_ncurses:
	$(CC) ui/ui_conformance_test.c $(NCURSES_SRCS) \
	   	init.o	mem.o curskeys.o $(LDFLAGS) -lcm -o ui/ui_conformance_ncurses
	@echo "Run ./ui_conformance_ncurses from a terminal to execute the test"

form:	menu
	ln -sf menu form
pick:	menu
	ln -sf menu pick
view:	menu
	ln -sf menu view
ckeys:	menu
	ln -sf menu ckeys

man: $(MANPAGES)

enterchr: enterchr.c
	$(CC) $< -o $@ -Wl,-rpath,$(RPATH)

enterstr: enterstr.c
	$(CC) $< -o $@ -Wl,-rpath,$(RPATH)

stripansi: stripansi.c
	$(CC) $< -o $@ -Wl,-rpath,$(RPATH)

timer: timer.c
	$(CC) $< -o $@ -Wl,-rpath,$(RPATH)

detach: detach.c
	$(CC) $< -o $@ -Wl,-rpath,$(RPATH)

rsh:	rsh.c
	$(CC) $< -o $@

rsh_static:	rsh.c
	$(CC) -static $< -o $@

rsh_pam:	rsh.c
	$(CC) -DRSH_PAM $< -o $@ -lpam -lpam_misc

ui/ui_hello:	ui/ui_hello.c $(COMMON_OBJS) $(LIB_SHARED)
	$(CC) $< $(COMMON_OBJS) -o $@ $(LDFLAGS)
	@echo $(COMMON_OBJS)

# ifeq ($(UI), "-DNOTCURSES_UI")

ui/ui_visual:	ui/ui_visual.c $(COMMON_OBJS) $(LIB_SHARED)
	$(CC) $< $(COMMON_OBJS) -o $@ $(LDFLAGS)
	@echo $(COMMON_OBJS)

# endif

lf: lf.c
	$(CC) $< -o $@ -Wl,-rpath,$(RPATH)

$(EXP1): $(EXP1).c $(EXP1).h
	$(CC) $(CC_EXTRA) $< -o $@

$(EXP2): $(EXP2).c $(EXP2).h $(LIB_SHARED)
	$(CC) $(CC_EXTRA) $< -o $@ $(LDFLAGS)

%:	%.c $(LIB_SHARED)
	$(CC) $< -o $@ $(LDFLAGS)

%.o:	%.c
	$(CC) 	-c $< -fPIC -o $@

iloan:	iloan.c
	$(CC) 	$< -lm -o $@

amort:	amort.c
	$(CC) 	$< -lm -o $@

whence:	whence.c
	$(CC) 	$< -o $@

$(LIB_SHARED): $(LIB_OBJS)
	$(CC) 	-shared -o $@ $^ $(SHARED_LDFLAGS)

$(LIB_STATIC): $(LIB_OBJS)
	ar rcs $@ $^

CMenu.conf:
	echo $(INSTALL_LIB_DIR) >CMenu.conf

cmenu.1.gz:	../docs/cmenu.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/cmenu.1.md -o cmenu.1
	gzip -f cmenu.1

lf.1.gz:	../docs/lf.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/lf.1.md -o lf.1
	gzip -f lf.1

rsh.1.gz:	../docs/rsh.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/rsh.1.md -o rsh.1
	gzip -f rsh.1

view.1.gz:	../docs/view.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/view.1.md -o view.1
	gzip -f view.1

form.1.gz:	../docs/form.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/form.1.md -o form.1
	gzip -f form.1

pick.1.gz:	../docs/pick.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/pick.1.md -o pick.1
	gzip -f pick.1

detach.1.gz:	../docs/detach.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/detach.1.md -o detach.1
	gzip -f detach.1

merge_ls_colors.1.gz:	../docs/merge_ls_colors.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/merge_ls_colors.1.md -o merge_ls_colors.1
	gzip -f merge_ls_colors.1

timer.1.gz:	../docs/timer.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/timer.1.md -o timer.1
	gzip -f timer.1

whence.1.gz:	../docs/whence.1.md
	pandoc -f markdown-smart -standalone --to man ../docs/whence.1.md -o whence.1
	gzip -f whence.1

clean:
	rm -rf $(BINEXES) $(CFLOW_OUTPUT) .user_id .group_id core scan-build* \
	CMenu.conf manifest.txt manifest.ls perf.* x xx* *.[aeos] *.diff *.so \
	*.cflow *.gc.. *.out *.1 *.1.gz CMakeFiles cmake_install.cmake \
	   	CMakeCache.txt CMakefile CMAKE_BUILD_TYPE=Debug gdb.log ui/*.o \
	ui/ui_conformance_notcurses ui/ui_conformance_ncurses ui_hello ui_visual \
	lf.help lf.debug lf_help lf_debug

helgrind: lf
	valgrind --tool=helgrind --log-file=helgrind/helgrind.out -s \
	    	./lf -H

valgrind: menu
	valgrind -v \
		--tool=memcheck \
	    --log-file=valgrind.out \
		--leak-check=full \
		--show-leak-kinds=definite \
		--show-reachable=no \
		--num-callers=30 \
		--leak-resolution=high \
		--track-origins=yes \
		--keep-debuginfo=yes \
		--suppressions=valgrind.supp \
		--gen-suppressions=all \
		./lf -H
# 		./view -L60 -C90 -w lsp.log

install:
	rm -f	$(INSTALL_LIB_DIR)/libcm*
	install -CDp 	$(COMMON_HDRS)	-t $(PREFIX)/include
	install -CDp	menu whence lf lfsort detach enterchr enterstr \
		iloan amort stripansi timer -t $(INSTALL_BIN_DIR)
	install -Dp -o root -g root -m 6711	rsh rsh_static rsh_pam -t $(INSTALL_BIN_DIR)
	install -CDp $(LIB_STATIC) -t $(INSTALL_LIB_DIR)
	install	-CDp $(LIB_SHARED) -T $(INSTALL_LIB_DIR)/$(LIB_SHARED).$(VERSION)
	install -CDp CMenu.conf -t /etc/ld.so.conf.d
	install -CDp rsh-auth-pc -t $(PAM_DIR) -o root -g root -m 644
	ln	-sf	$(PAM_DIR)/rsh-auth-pc $(PAM_DIR)/rsh-auth
	ln	-sf	$(INSTALL_LIB_DIR)/$(LIB_SHARED).$(VERSION) $(INSTALL_LIB_DIR)/$(LIB_SHARED)
	ln	-sf	$(INSTALL_LIB_DIR)/$(LIB_SHARED).$(VERSION) $(INSTALL_LIB_DIR)/$(LIB_SHARED).$(MAJOR)
	ln	-sf	$(INSTALL_BIN_DIR)/menu $(INSTALL_BIN_DIR)/form
	ln	-sf	$(INSTALL_BIN_DIR)/menu $(INSTALL_BIN_DIR)/pick
	ln	-sf	$(INSTALL_BIN_DIR)/menu $(INSTALL_BIN_DIR)/view
	ln	-sf	$(INSTALL_BIN_DIR)/menu $(INSTALL_BIN_DIR)/ckeys
	ldconfig
	install -CDp cmenu.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp lf.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp rsh.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp view.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp form.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp pick.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp whence.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp detach.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp timer.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp merge_ls_colors.1.gz	-t $(INSTALL_MAN_DIR)
	./chkinst Makefile $(PREFIX) 2>&1
	./manifest.sh
ifeq ($(DISPLAY_MANIFEST), 1)
	cat manifest.txt
endif

manifest:
	cat manifest.txt

install_man:
	install -CDp cmenu.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp lf.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp rsh.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp view.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp form.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp pick.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp whence.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp detach.1.gz	-t $(INSTALL_MAN_DIR)
	install -CDp timer.1.gz	-t $(INSTALL_MAN_DIR)

uninstall:
	rm -f $(INSTALL_BIN_DIR)/menu
	rm -f $(INSTALL_BIN_DIR)/form
	rm -f $(INSTALL_BIN_DIR)/pick
	rm -f $(INSTALL_BIN_DIR)/view
	rm -f $(INSTALL_BIN_DIR)/ckeys
	rm -f $(INSTALL_BIN_DIR)/detach
	rm -f $(INSTALL_BIN_DIR)/rsh
	rm -f $(INSTALL_BIN_DIR)/rsh_static
	rm -f $(INSTALL_BIN_DIR)/rsh_pam
	rm -f $(INSTALL_BIN_DIR)/enterchr
	rm -f $(INSTALL_BIN_DIR)/enterstr
	rm -f $(INSTALL_BIN_DIR)/stripansi
	rm -f $(INSTALL_BIN_DIR)/timer
	rm -f $(INSTALL_BIN_DIR)/lf
	rm -f $(INSTALL_LIB_DIR)/libcm.so*
	rm -f $(INSTALL_MAN_DIR)/cmenu.1.gz
	rm -f $(INSTALL_MAN_DIR)/cmenu.1.gz
	rm -f $(INSTALL_MAN_DIR)/lf.1.gz
	rm -f $(INSTALL_MAN_DIR)/rsh.1.gz
	rm -f $(INSTALL_MAN_DIR)/view.1.gz
	rm -f $(INSTALL_MAN_DIR)/form.1.gz
	rm -f $(INSTALL_MAN_DIR)/pick.1.gz
	rm -f $(INSTALL_MAN_DIR)/whence.1.gz
	rm -f $(INSTALL_MAN_DIR)/detach.1.gz
	rm -f $(INSTALL_MAN_DIR)/timer.1.gz
