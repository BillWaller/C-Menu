CMAKE_INSTALL_PREFIX=$HOME/menuapp

CMENU_HOME=$HOME/menuapp

BIN_INSTALL_DIR=$HOME/menuapp/bin

CMENU_SRC=/usr/local/src/C-Menu/src
MAN_SOURCE_DIR=/usr/local/src/C-Menu/docs

CMAKE_BUILD=/usr/local/src/C-Menu/src/build

MAN_INSTALL_DIR=$CMENU_HOME/man/man1




1. compile and install in $(INSTALL_MAN_DIR)

timer.1.gz
docs/cmenu.1.md
docs/form.1.md
docs/lf.1.md
docs/pick.1.md
docs/rsh.1.md
docs/timer.1.md
docs/view.1.md
docs/whence.1.md

Makefile rulse for timer.1.gz:

timer.1.gz:	$(MAN_SOURCE_DIR)/timer.1.md
	pandoc -f markdown-smart -standalone --to man $(MAN_SOURCE_DIR)/timer.1.md -o timer.1
	gzip -f timer.1

install -CDp timer.1.gz	-t $(MAN_INSTALL_DIR)

