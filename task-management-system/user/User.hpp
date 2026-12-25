#ifndef _USER_
#define _USER_

#include <string>

class User {
    private:
        static long nextId;
        long        id;
        std::string name;

    public: 
        User(long _id, const std::string &_name) {
            id = _id;
            name = _name;
        }

        long GetId() const {
            return id;
        }

        const std::string & GetName() const {
            return name;
        }

        static User CreateUser(const std::string &name) {
            return User(nextId++, name);
        }
};

#endif