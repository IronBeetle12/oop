#pragma once
#include "Brigade.h"
#include "IRelWriter.h"

class RelService {
private:
    Brigade& brigade_;
    IRelWriter& writer_;

    void validate(std::size_t a, std::size_t b) const;

public:
    RelService(Brigade& brigade, IRelWriter& writer);

    void addFriend(std::size_t a, std::size_t b);
    void addEnemy(std::size_t a, std::size_t b);
    void removeFriend(std::size_t a, std::size_t b);
    void removeEnemy(std::size_t a, std::size_t b);
    void removeAll(std::size_t id);
};
