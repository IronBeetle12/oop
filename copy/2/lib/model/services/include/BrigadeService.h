#pragma once
#include "Brigade.h"
#include "IRelWriter.h"
#include <memory>

class BrigadeService {
private:
    Brigade& brigade_;
    IRelWriter& writer_;

public:
    BrigadeService(Brigade& brigade, IRelWriter& writer);

    void hire(std::unique_ptr<IEmployee> emp);
    void fire(std::size_t id);
    void promote(std::size_t id, double newQuality);
    void setForeman(std::size_t id);
};
