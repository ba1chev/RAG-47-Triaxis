#pragma once

#include <iostream>

#include "src/pipeline/pipeline_step/PipelineStepBase.h"
#include "src/pipeline/pipeline_step/PipelineStepType.h"


class PipelineStepFactoryBase {
public:
    virtual PipelineStepBase* create(PipelineStepType type,
        std::istream& is) const = 0;
    virtual ~PipelineStepFactoryBase() = default;
};
