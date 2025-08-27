#include "analysis_pipeline/core/stages/base_stage.h"
#include <chrono>
#include <spdlog/spdlog.h>

BaseStage::BaseStage() = default;
BaseStage::~BaseStage() = default;

void BaseStage::Init(const nlohmann::json& parameters,
                     PipelineDataProductManager* dataProductManager) {
    parameters_ = parameters;
    dataProductManager_ = dataProductManager;
    OnInit();
}

void BaseStage::Run() {
    auto start = std::chrono::high_resolution_clock::now();

    Process();  // call derived class implementation

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;

    spdlog::debug("[BaseStage] '{}' executed in {} ms", Name(), duration.count());
}

PipelineDataProductManager* BaseStage::getDataProductManager() const {
    return dataProductManager_;
}
