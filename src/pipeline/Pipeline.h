#pragma once

#include <cstddef>
#include <cstdint>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/utils/my_heterogeneous_vector/MyHeterogeneousVector.hpp"
#include "src/deserialization/DeserializationBase.h"
#include "src/serialization/SerializationBase.h"
#include "src/feature/FeatureBase.h"
#include "src/computation/ComputationBase.h"
#include "src/metric/MetricBase.h"
#include "src/pipeline/PipelineDataType.h"
#include "src/pipeline/pipeline_step/PipelineStepBase.h"


class Pipeline {
private:
    MyHeterogeneousVector<PipelineStepBase> pipelineSteps;
    MyHeterogeneousVector<DeserializationBase> deserializations;
    MyHeterogeneousVector<FeatureBase> features;
    MyHeterogeneousVector<ComputationBase> computations;
    MyHeterogeneousVector<MetricBase> metrics;
    MyHeterogeneousVector<SerializationBase> serializations;

    MyVector<MyString> trainQuestions;
    MyMatrix<size_t> trainLabels;
    MyVector<MyString> testQuestions;
    MyMatrix<size_t> testLabels;
    MyHeterogeneousVector<ComputationBase> models;
    MyVector<MyMatrix<size_t>> predictions;

    MyVector<MyString> decodeQuestions(const MyVector<uint8_t>& data) const;
    MyVector<size_t> decodeLabels(const MyVector<uint8_t>& data) const;
    MyMatrix<size_t> appendColumn(const MyMatrix<size_t>& labels,
        const MyVector<size_t>& column) const;
    MyVector<uint8_t> encodePredictions(const size_t modelIndex,
        const size_t axis) const;
    double computeExactProfileRate(const MyMatrix<size_t>& predictions,
        const MyMatrix<size_t>& labels) const;
    void printResults(const MyMatrix<double>& results) const;

public:
    Pipeline();
    void execute();

    void addMetric(MetricBase* metric);
    void addFeature(FeatureBase* feature);
    void addSerialization(SerializationBase* serialization);
    void addPipelineStep(PipelineStepBase* pipelineStep);
    void addDeserialization(DeserializationBase* deserialization);
    void addComputation(ComputationBase* computation);

    void load(const size_t deserializationIndex, PipelineDataType target);
    void train();
    void test();
    void save(const size_t serializationIndex, const size_t modelIndex,
        const size_t axis);
};
