---
layout: home

hero:
  name: My Hunter
  text: The Duck Hunt Legacy
  tagline: A small, robust 2D shooting game written in C with CSFML — and a clean reference for making your first video game.
  image:
    src: /gameplay.png
    alt: My Hunter gameplay
  actions:
    - theme: brand
      text: Get started
      link: /guide/getting-started
    - theme: alt
      text: Architecture
      link: /architecture/overview
    - theme: alt
      text: View on GitHub
      link: https://github.com/Jordanamouzoun/MY_HUNTER

features:
  - icon: 🎯
    title: Mouse-driven gameplay
    details: Aim with a custom crosshair and click to shoot birds flying across the screen. The score updates live.
  - icon: 🐦
    title: Sprite-sheet animation
    details: Two birds animate from sprite sheets, timed by an sfClock so speed is independent of your frame rate.
  - icon: 🧠
    title: Memory-clean & robust
    details: Verified leak-free with AddressSanitizer and hardened against missing assets, bad input and failed allocations.
  - icon: 📦
    title: Easy to run
    details: One make command natively, or a ready-made Docker image. Clear structure, documented header, no global state.
---

## What is this?

**My Hunter** is a Duck Hunt-inspired mini game built for an EPITECH first-year
graphics unit. This documentation explains **how it works internally** — the
game loop, event handling, rendering, resource management and every module — so
you can read it, extend it, or reuse the patterns in your own CSFML projects.

New here? Start with the [Introduction](/guide/introduction), then
[Getting started](/guide/getting-started) to build and run it.
