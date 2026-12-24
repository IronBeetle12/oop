#pragma once
#include "Brigade.h"
#include "IRelReader.h"
#include "IRelWriter.h"
#include "IRandomGenerator.h"

class SimulationService {
private:
    Brigade& brigade_;
    IRandomGenerator& rng_;
    IRelReader& reader_;
    IRelWriter& writer_;

public:
    SimulationService(Brigade& brigade, IRandomGenerator& rng,
                      IRelReader& reader, IRelWriter& writer);

    void simulateDay();
};
