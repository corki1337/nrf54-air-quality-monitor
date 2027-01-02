cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(nrf54-air-quality-monitor)

target_sources(app PRIVATE src/main.c src/ui.c src/presence_buttons.c src/air_sensor.c src/fsm.c)
