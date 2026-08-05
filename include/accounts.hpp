#ifndef NAIVE_ACCOUNTS_H
#define NAIVE_ACCOUNTS_H

#include <string>

namespace naivecoin {
inline namespace v1 {
    // an accounts address.
    struct Address {
        std::string value{""};
    };

    // an accounts address.
    struct Account {
        Address address;
        int balance = 0;
        int total_sent = 0;
        int total_rec = 0;
    };

    // generates an address for a new account.
    std::string generate_address(Account new_account);

}}

#endif // !NAIVE_ACCOUNTS_H
