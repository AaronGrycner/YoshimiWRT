#include "Header.h"

int main() {
    Firewall firewall;

    Rule rule;
    rule.set_option("name", "test_rule");
    rule.set_option("src", "lan");

    firewall.add_entry(rule);
    firewall.remove_entry(rule);
    firewall.print_config_file();

    firewall.commit();

    return 0;
}
