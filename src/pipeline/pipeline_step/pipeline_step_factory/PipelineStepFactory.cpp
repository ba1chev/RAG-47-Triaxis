#include <stdexcept>

#include "src/pipeline/pipeline_step/pipeline_step_factory/PipelineStepFactory.h"
#include "src/pipeline/pipeline_step/pipeline_step_deserialization/PipelineStepDeserialization.h"
#include "src/pipeline/pipeline_step/pipeline_step_serialization/PipelineStepSerialization.h"
#include "src/pipeline/pipeline_step/pipeline_step_testing/PipelineStepTesting.h"
#include "src/pipeline/pipeline_step/pipeline_step_training/PipelineStepTraining.h"


size_t PipelineStepFactory::readSize(std::istream& is) const {
    // reading a signed value so negative sizes are rejected
    long long value = 0;
    is >> value;
    if (!is || value < 0) {
        throw std::runtime_error("Invalid pipeline step input");
    }

    return (size_t)value;
}

PipelineDataType PipelineStepFactory::readDataType(std::istream& is) const {
    int dataTypeInt = 0;
    is >> dataTypeInt;
    if (!is) {
        throw std::runtime_error("Invalid pipeline step input");
    }

    return (PipelineDataType)dataTypeInt;
}

PipelineStepBase* PipelineStepFactory::create(PipelineStepType type,
    std::istream& is) const {
    switch (type) {
        case PipelineStepType::PipelineStepDeserialization: {
            // reading which deserialization to use and where to load its data
            const size_t deserializationIndex = this->readSize(is);
            const PipelineDataType target = this->readDataType(is);

            return new PipelineStepDeserialization(deserializationIndex,
                target);
        }
        case PipelineStepType::PipelineStepSerialization: {
            // reading the serialization and the model and axis to save
            const size_t serializationIndex = this->readSize(is);
            const size_t modelIndex = this->readSize(is);
            const size_t axis = this->readSize(is);

            return new PipelineStepSerialization(serializationIndex,
                modelIndex, axis);
        }
        case PipelineStepType::PipelineStepTesting: {
            return new PipelineStepTesting();
        }
        case PipelineStepType::PipelineStepTraining: {
            return new PipelineStepTraining();
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
