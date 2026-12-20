#pragma once

#include "src/pipeline/pipeline_step/PipelineStepType.h"


class Pipeline;

class PipelineStepBase {
public:
    virtual void execute(Pipeline& pipeline) const = 0;
    virtual PipelineStepType getType() const = 0;
    virtual PipelineStepBase* clone() const = 0;
    virtual ~PipelineStepBase() = default;
};
