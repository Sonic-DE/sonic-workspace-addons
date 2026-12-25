# SPDX-FileCopyrightText: 2025 Bohdan Onofriichuk <bogdan.onofriuchuk@gmail.com>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(bbcukmet INSTALL_NAMESPACE "plasma/weather_ions")

target_sources(bbcukmet PRIVATE
    ion_bbcukmet.cpp
    ion_bbcukmet.h
)

target_link_libraries(bbcukmet PRIVATE
    plasmaweatherion
    KF6::KIOCore
    Sonic::Logging
)
