# * -------------------------- Manual build script -------------------------- *
# | Author : BlankoDev (Loevan Liautaud)                                      |
# | Date : 12-10-2026                                                         |
# | Descripton :                                                              |
# |     This script is made to replicate how qtcreator compile a project.     |
# |     This was made for testing or using an other IDE.                      |
# * ------------------------------------------------------------------------- *


all:
	mkdir -p build
	cd build && qmake ../capture-flag.pro && make

clean:
	rm -r build