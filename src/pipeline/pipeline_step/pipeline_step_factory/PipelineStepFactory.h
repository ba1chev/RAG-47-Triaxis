#pragma once

#include <cstddef>
#include <iostream>

#include "src/pipeline/PipelineDataType.h"
#include "src/pipeline/pipeline_step/pipeline_step_factory/PipelineStepFactoryBase.h"


class PipelineStepFactory: public PipelineStepFactoryBase {
private:
    size_t readSize(std::istream& is) const;
    PipelineDataType readDataType(std::istream& is) const;

public:
    PipelineStepBase* create(PipelineStepType type,
        std::istream& is) const override;
};
