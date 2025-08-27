#ifndef ANALYSIS_PIPELINE_STAGES_BASESTAGE_H
#define ANALYSIS_PIPELINE_STAGES_BASESTAGE_H

#include <TObject.h>
#include <string>
#include <memory>
#include <nlohmann/json.hpp>
#include "analysis_pipeline/core/data/pipeline_data_product_manager.h"

class BaseStage : public TObject {
public:
    BaseStage();
    virtual ~BaseStage();

    // Initialize stage parameters and pointer to shared data product manager
    void Init(const nlohmann::json& parameters,
              PipelineDataProductManager* dataProductManager);

    // Public wrapper for execution
    void Run();

    virtual std::string Name() const = 0;

protected:
    // Derived classes implement this instead of Process()
    virtual void Process() = 0;

    // Optional per-stage initialization
    virtual void OnInit() {}

    PipelineDataProductManager* getDataProductManager() const;

    nlohmann::json parameters_;

private:
    PipelineDataProductManager* dataProductManager_ = nullptr;

    ClassDef(BaseStage, 3)  // increment version due to interface change
};

#endif // ANALYSIS_PIPELINE_STAGES_BASESTAGE_H
