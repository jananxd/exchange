//
// Created by john carlo miel on 12/25/26.
//

#ifndef HFT_USER_H
#define HFT_USER_H
#include <string>

class User {
private:
    int m_id{};
    std::string m_name{};
public:
    User(int id, std::string_view name);
};

#endif //HFT_USER_H
