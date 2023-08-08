cmake_minimum_required(VERSION 3.26)
project(YoshimiWRT)

set(CMAKE_CXX_STANDARD 23)

add_executable(YoshimiWRT main.cpp
        Firewall.cpp
        Firewall.h
        Rule.h
        Zone.h
        Firewall_Entry.cpp
        Firewall_Entry.h
        Forwarding.h
        Redirect.h
        Defaults.h
        IP_Set.h
        Header.h
)

find_package(libtins CONFIG REQUIRED)
target_link_libraries(YoshimiWRT PRIVATE tins)