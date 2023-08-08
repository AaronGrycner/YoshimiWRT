//
// Created by aaron on 8/7/23.
//

#ifndef YOSHIMIWRT_FIREWALL_ENTRY_H
#define YOSHIMIWRT_FIREWALL_ENTRY_H

#include <unordered_map>
#include <string>
#include <vector>

struct List {
    std::vector<std::string> items;
    std::string name;
};

class Firewall_Entry {
protected:
    std::string type, name, value;
    std::unordered_map<std::string, List> lists;
    std::unordered_map<std::string, std::string> options;

public:
    Firewall_Entry()=default;

    bool operator ==(const Firewall_Entry& other) const;
    bool operator !=(const Firewall_Entry& other) const;

    virtual std::string string() const;
    void set_option(const std::string& option_name, std::string value) { options[option_name] = std::move(value); };
    void add_to_list(const std::string& list_name, std::string value) { lists[list_name].items.emplace_back(std::move(value)); };

};


#endif //YOSHIMIWRT_FIREWALL_ENTRY_H
