#pragma once

#include "src/pipeline/pipeline_step/PipelineStepBase.h"


class PipelineStepTesting: public PipelineStepBase {
public:
    void execute(Pipeline& pipeline) const override;
    PipelineStepType getType() const override;
    PipelineStepBase* clone() const override;
};
