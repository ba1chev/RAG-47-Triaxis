#pragma once

#include <cstddef>

#include "src/pipeline/pipeline_step/PipelineStepBase.h"


class PipelineStepSerialization: public PipelineStepBase {
private:
    size_t serializationIndex = 0;
    size_t modelIndex = 0;
    size_t axis = 0;

public:
    PipelineStepSerialization(const size_t serializationIndex,
        const size_t modelIndex, const size_t axis);

    void execute(Pipeline& pipeline) const override;
    PipelineStepType getType() const override;
    PipelineStepBase* clone() const override;
};
