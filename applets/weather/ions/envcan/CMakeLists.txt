# SPDX-FileCopyrightText: 2025 Bohdan Onofriichuk <bogdan.onofriuchuk@gmail.com>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(envcan INSTALL_NAMESPACE "plasma/weather_ions")

target_sources(envcan PRIVATE
    ion_envcan.cpp
    ion_envcan.h
)

target_link_libraries(envcan PRIVATE
    plasmaweatherion
    KF6::KIOCore
    Sonic::Logging
)
