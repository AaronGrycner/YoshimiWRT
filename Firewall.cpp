//
// Created by aaron on 8/6/23.
//

#include "Firewall.h"

#include <memory>

bool Firewall::reload_firewall() {
    FILE* fp;

    fp = popen("/etc/init.d/firewall reload", "r");

    return pclose(fp) == 0;
}

Firewall::Firewall() {
    if (!file.is_open()) {
        throw std::runtime_error("Could not open firewall config file");
    }

    if (!make_backup()) {
        throw std::runtime_error("Could not make backup of firewall config file");
    }

    parse_firewall_file();
}

bool Firewall::make_backup() {
    std::ofstream out(CONFIG_FILE_PATH + ".bak");

    if (out.is_open()) {
        out << file.rdbuf();
        return true;
    }

    return false;
}

void Firewall::parse_firewall_file() {
    file.clear();
    file.seekg(0);

    while (!file.eof()) {
        entries.emplace_back(get_next_entry());
        file.peek();
    }
}

std::unique_ptr<Firewall_Entry> Firewall::get_next_entry() {
    std::string temp;
    std::unique_ptr<Firewall_Entry> entry;

    // get type of entry
    getline(file, temp);

    // set entry to correct type
    if (temp.substr(temp.find_first_of(' ') + 1) == "defaults") entry = std::make_unique<Defaults>();
    else if (temp.substr(temp.find_first_of(' ') + 1) == "rule") entry = std::make_unique<Rule>();
    else if (temp.substr(temp.find_first_of(' ') + 1) == "zone") entry = std::make_unique<Zone>();
    else if (temp.substr(temp.find_first_of(' ') + 1) == "forwarding") entry = std::make_unique<Forwarding>();
    else if (temp.substr(temp.find_first_of(' ') + 1) == "redirect") entry = std::make_unique<Redirect>();

    getline(file, temp);
    while (!temp.empty()) {
        std::string name, value, type;  // create placeholder strings

        type = temp.substr(temp.find_first_not_of(" \t"), temp.find_first_of(" \t", temp.find_first_not_of(" \t") + 1) - temp.find_first_not_of(" \t")); // get type of option
        name = temp.substr(type.size() + 2, (temp.find_last_of(' ')) - type.size() - 2); // get name of option
        value = temp.substr(temp.find_first_of('\'') + 1, temp.find_last_of('\'') - temp.find_first_of('\'') - 1); // get value of option

        if (type == "option") {
            entry->set_option(name, value);
        }
        else if (type == "list") {
            entry->add_to_list(name, value);
        }
        temp.clear();
        getline(file, temp);
    }
    std::string s = entry->string(); // DEBUG DEBUG

    return entry;
}

void Firewall::print_config_file() {
    for (auto& entry : entries) {
        std::cout << entry->string() << std::endl;
    }
}

bool Firewall::commit() {
    std::ofstream out(CONFIG_FILE_PATH);

    if (out){
        for (auto& entry : entries) {
            out << entry->string() << std::endl;
        }

        out.close();
        reload_firewall();
        return true;
    }
    return false;
}