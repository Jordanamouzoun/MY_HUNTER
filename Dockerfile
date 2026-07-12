# =============================================================================
#  my_hunter - reproducible build & run environment
#
#  my_hunter is a graphical (CSFML) game, so the container needs access to an
#  X server on the host to display its window. See docker-compose.yml and the
#  README "Run with Docker" section for how to forward the display.
# =============================================================================
FROM ubuntu:22.04

# Never block the build on interactive apt prompts.
ENV DEBIAN_FRONTEND=noninteractive

# Build toolchain + CSFML. libcsfml-dev pulls in SFML, OpenAL, FreeType and
# the X11 client libraries needed at runtime. libpulse0 lets OpenAL route sound
# to a forwarded PulseAudio server (optional; the game runs fine without audio).
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        libcsfml-dev \
        libpulse0 \
    && rm -rf /var/lib/apt/lists/*

# Fall back to a silent audio device when no PulseAudio/ALSA backend is
# reachable, so the game never floods stderr with OpenAL errors in a container.
ENV ALSOFT_DRIVERS=pulse,alsa,null

WORKDIR /app

# Copy only what is needed to build (see .dockerignore for what is skipped).
COPY Makefile ./
COPY include ./include
COPY src ./src
COPY assets ./assets

# Compile the game (produces ./my_hunter).
RUN make

# The working directory is /app, so assets/ resolves correctly at runtime.
CMD ["./my_hunter"]
