//
// Created by aaron on 8/6/23.
//

#ifndef YOSHIMIWRT_FIREWALL_H
#define YOSHIMIWRT_FIREWALL_H

#include <memory>
#include <iostream>
#include <fstream>
#include <vector>
#include "Rule.h"
#include "Defaults.h"
#include "IP_Set.h"
#include "Redirect.h"
#include "Forwarding.h"
#include "Zone.h"

typedef uint32_t ipv4_address;

const std::string CONFIG_FILE_PATH = "../firewall.conf";

class Firewall {
private:
    std::vector<std::unique_ptr<Firewall_Entry>> entries;
    std::fstream file{CONFIG_FILE_PATH};

    std::unique_ptr<Firewall_Entry> get_next_entry();

    void parse_firewall_file();
    bool make_backup();
    bool has_default();

    static bool reload_firewall();

public:
    Firewall();

    void print_config_file();
    bool commit();

    template <class T> void add_entry(const T &entry);
    template <class T> void remove_entry(const T &entry);

};


// TEMPLATE FUNCTIONS //

template<class T>
void Firewall::add_entry(const T &entry) {
    entries.emplace_back(std::make_unique<T>(entry));
}

template<class T>
void Firewall::remove_entry(const T &entry) {
    entries.erase(std::remove_if(entries.begin(), entries.end(), [&entry](const std::unique_ptr<Firewall_Entry>& e) {
        return *e == entry;
    }), entries.end());
}





#endif //YOSHIMIWRT_FIREWALL_H
