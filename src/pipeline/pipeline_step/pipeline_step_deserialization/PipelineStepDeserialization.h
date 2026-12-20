#pragma once

#include <cstddef>

#include "src/pipeline/PipelineDataType.h"
#include "src/pipeline/pipeline_step/PipelineStepBase.h"


class PipelineStepDeserialization: public PipelineStepBase {
private:
    size_t deserializationIndex = 0;
    PipelineDataType target = PipelineDataType::PipelineDataTrainQuestions;

public:
    PipelineStepDeserialization(const size_t deserializationIndex,
        PipelineDataType target);

    void execute(Pipeline& pipeline) const override;
    PipelineStepType getType() const override;
    PipelineStepBase* clone() const override;
};
