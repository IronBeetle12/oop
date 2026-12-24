#include "ConsoleView.h"
#include "ForemanMapper.h"
#include "JsonBrigadeSerializer.h"
#include "MainPresenter.h"
#include "MapperService.h"
#include "MasterMapper.h"
#include "Model.h"
#include "RandomGenerator.h"
#include "RelMapper.h"
#include "WorkerMapper.h"
#include <exception>
#include <iostream>
#include <memory>

int main() {
    try {
        MapperService mapperService;
        mapperService.registerMapper(std::make_unique<WorkerMapper>());
        mapperService.registerMapper(std::make_unique<MasterMapper>());
        mapperService.registerMapper(std::make_unique<ForemanMapper>());

        RelMapper relMapper;
        auto serializer = std::make_unique<JsonBrigadeSerializer>(mapperService, relMapper);
        auto rng = std::make_unique<StdRandomGenerator>();

        Model model(std::move(rng), std::move(serializer));

        ConsoleView view;
        MainPresenter presenter(model, view);
        view.setPresenter(presenter);

        view.run();
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Fatal application error: " << ex.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal application error.\n";
        return 1;
    }
}
