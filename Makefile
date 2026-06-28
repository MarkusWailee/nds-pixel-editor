# SPDX-License-Identifier: CC0-1.0
#
# SPDX-FileContributor: Adrian "asie" Siekierka, 2024

BLOCKSDS	?= /opt/blocksds/core

# User config

NAME		:= app
GAME_TITLE	:= My App Demo
GAME_SUBTITLE	:= MyApp

include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile
