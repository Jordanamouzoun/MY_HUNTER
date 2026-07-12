##
## EPITECH PROJECT, 2023
## my_hunter
## File description:
## Build rules for the my_hunter game (binary, clean, fclean, re).
##

NAME        =   my_hunter

CC          ?=  gcc

SRC_DIR     =   src
OBJ_DIR     =   build
INC_DIR     =   include

SRC         =   $(SRC_DIR)/main.c      \
                $(SRC_DIR)/update.c    \
                $(SRC_DIR)/game.c      \
                $(SRC_DIR)/resources.c \
                $(SRC_DIR)/help.c

OBJ         =   $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Mandatory flags. `override ... +=` guarantees they are kept even when the
# caller passes their own CFLAGS/CPPFLAGS (e.g. `make CFLAGS=-O2`).
# -Wno-deprecated-declarations silences a warning emitted by CSFML's own
# <SFML/Window/Event.h> header (sfMouseWheelEvent), which we cannot fix.
override CPPFLAGS   +=  -I$(INC_DIR)
override CFLAGS     +=  -std=gnu11 -Wall -Wextra -Wno-deprecated-declarations

LDLIBS      =   -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

# Convenience: build (if needed) and launch the game.
run: $(NAME)
	./$(NAME)

# ---------------------------------------------------------------------------
# Docker convenience
#
# `make docker`  -> build the image and run the game with the host display.
# `make docker-build` -> just build the image.
# `make docker-run` -> run an already-built image (no build step).
# `make docker-clean` -> remove the built image.
#
# Two things make Docker fiddly on some setups and are handled automatically:
#   * A remote/SSH Docker *context* can hijack the build; DOCKER_CONTEXT pins
#     the local daemon (override with `make docker DOCKER_CONTEXT=<name>`).
#   * If your user is not in the `docker` group, the socket needs root, so the
#     recipe transparently falls back to `sudo` (you may be asked for your
#     password).
# ---------------------------------------------------------------------------
DOCKER_CONTEXT  ?=  default
IMAGE           ?=  my_hunter:latest
# Lazily-evaluated: only runs when a docker target is actually invoked, so it
# never slows down a normal `make`.
DOCKER          =   $(shell docker --context $(DOCKER_CONTEXT) info >/dev/null 2>&1 \
                        || echo sudo) docker --context $(DOCKER_CONTEXT)
# Host PulseAudio socket, if any (WSLg or a regular Linux session), so the game
# can have sound inside the container. Empty when there is none.
PULSE_SOCK      =   $(firstword $(wildcard /mnt/wslg/PulseServer \
                        /run/user/$(shell id -u)/pulse/native))
# Options shared by `docker` and `docker-run`:
#   * DISPLAY + the X11 socket make the game window visible.
#   * ALSOFT_DRIVERS="...,null" makes OpenAL fall back to a silent device when
#     no audio backend is reachable, instead of flooding stderr with AL errors.
#   * PULSE_SERVER + the socket forward sound when a host socket exists.
DOCKER_RUN_FLAGS =  --rm \
                    -e DISPLAY="$(DISPLAY)" \
                    -e ALSOFT_DRIVERS="pulse,alsa,null" \
                    $(if $(PULSE_SOCK),-e PULSE_SERVER=unix:/tmp/pulse-native \
                        -v "$(PULSE_SOCK):/tmp/pulse-native") \
                    -v /tmp/.X11-unix:/tmp/.X11-unix:rw

# --provenance=false skips BuildKit's provenance/attestation step. It isn't
# useful for a local game image and avoids a harmless "current commit
# information was not captured" warning when building via sudo (git then runs
# as root against your user-owned repo and hits its dubious-ownership guard).
docker-build:
	$(DOCKER) build --provenance=false -t $(IMAGE) .

# Build (if needed) then run. The leading `-` lets Ctrl-C (the container exiting
# on SIGINT) end the run without make reporting a scary "Error 1".
docker: docker-build
	-xhost +local: >/dev/null 2>&1 || true
	-$(DOCKER) run $(DOCKER_RUN_FLAGS) $(IMAGE)

# Run an already-built image without rebuilding it.
docker-run:
	-xhost +local: >/dev/null 2>&1 || true
	-$(DOCKER) run $(DOCKER_RUN_FLAGS) $(IMAGE)

# Remove the built image (leading `-` so it is a no-op when nothing to remove).
docker-clean:
	-$(DOCKER) rmi -f $(IMAGE)

# ---------------------------------------------------------------------------
# Documentation site (VitePress). Requires a *Linux* Node 18+.
#
# Common WSL trap: the Windows Node (/mnt/c/...) is first on PATH and cannot
# operate on a \\wsl.localhost\... path, which breaks `npm install`. This target
# detects that and tells you how to fix it (install a Linux Node, e.g. via nvm).
# ---------------------------------------------------------------------------
docs:
	@command -v npm >/dev/null 2>&1 || { \
		echo "npm not found. Install a Linux Node 18+ (nvm recommended)."; exit 1; }
	@case "$$(command -v npm)" in /mnt/*) \
		echo "ERROR: '$$(command -v npm)' is the WINDOWS npm; it cannot build a WSL path."; \
		echo "Install a Linux Node inside WSL, e.g. with nvm:"; \
		echo "  curl -o- https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.1/install.sh | bash"; \
		echo "  exec \$$SHELL && nvm install 20"; \
		exit 1 ;; esac
	cd docs && npm install && npm run docs:dev

.PHONY: all clean fclean re run docker docker-build docker-run docker-clean docs
