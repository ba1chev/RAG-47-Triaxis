#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "src/pipeline/Pipeline.h"


Pipeline::Pipeline() = default;

MyVector<MyString> Pipeline::decodeQuestions(
    const MyVector<uint8_t>& data) const {
    const uint8_t newLine = '\n';

    MyVector<MyString> questions;
    MyVector<char> question;
    for (size_t i = 0; i < data.getSize(); i++) {
        if (data[i] == 0) {
            throw std::runtime_error("Question data contains a zero byte");
        }

        if (data[i] != newLine) {
            question.pushBack((char)data[i]);
        }

        const bool isLast = i + 1 == data.getSize();
        if ((data[i] == newLine || isLast) && !question.isEmpty()) {
            question.pushBack('\0');
            questions.pushBack(MyString(question.getData()));
            question.clear();
        }
    }

    return questions;
}

MyVector<size_t> Pipeline::decodeLabels(const MyVector<uint8_t>& data) const {
    MyVector<size_t> labels(data.getSize());
    for (size_t i = 0; i < data.getSize(); i++) {
        labels.pushBack(data[i]);
    }

    return labels;
}

MyMatrix<size_t> Pipeline::appendColumn(const MyMatrix<size_t>& labels,
    const MyVector<size_t>& column) const {
    if (column.isEmpty()) {
        throw std::runtime_error("Label data is empty");
    }

    const size_t countOfCols = labels.getCountOfCols();
    if (countOfCols > 0 && labels.getCountOfRows() != column.getSize()) {
        throw std::invalid_argument("Label axes must have the same size");
    }

    MyMatrix<size_t> result(column.getSize(), countOfCols + 1);
    for (size_t i = 0; i < column.getSize(); i++) {
        for (size_t k = 0; k < countOfCols; k++) {
            result(i, k) = labels(i, k);
        }
        result(i, countOfCols) = column[i];
    }

    return result;
}

MyVector<uint8_t> Pipeline::encodePredictions(const size_t modelIndex,
    const size_t axis) const {
    if (modelIndex >= this->predictions.getSize()) {
        throw std::out_of_range("Pipeline model index out of range");
    }

    const MyVector<size_t> column =
        this->predictions[modelIndex].getColumn(axis);
    MyVector<uint8_t> data(column.getSize());
    for (size_t i = 0; i < column.getSize(); i++) {
        if (column[i] > UINT8_MAX) {
            throw std::runtime_error("Prediction does not fit in a byte");
        }
        data.pushBack((uint8_t)column[i]);
    }

    return data;
}

double Pipeline::computeExactProfileRate(const MyMatrix<size_t>& predictions,
    const MyMatrix<size_t>& labels) const {
    size_t countOfExact = 0;
    for (size_t i = 0; i < labels.getCountOfRows(); i++) {
        bool isExact = true;
        for (size_t k = 0; k < labels.getCountOfCols(); k++) {
            isExact = isExact && predictions(i, k) == labels(i, k);
        }

        if (isExact) {
            countOfExact += 1;
        }
    }

    return (double)countOfExact / (double)labels.getCountOfRows();
}

void Pipeline::printResults(const MyMatrix<double>& results) const {
    const size_t countOfComputations = this->computations.getSize();
    const size_t countOfMetrics = this->metrics.getSize();
    const size_t countOfAxes = this->testLabels.getCountOfCols();

    std::cout << std::setw(6) << "model" << std::setw(9) << "feature"
        << std::setw(13) << "computation";
    for (size_t k = 0; k < countOfAxes; k++) {
        for (size_t m = 0; m < countOfMetrics; m++) {
            std::cout << std::setw(6) << "axis " << k << " m" << m;
        }
    }
    std::cout << std::setw(10) << "exact" << std::endl;

    std::cout << std::fixed << std::setprecision(4);
    for (size_t i = 0; i < results.getCountOfRows(); i++) {
        std::cout << std::setw(6) << i
            << std::setw(9) << i / countOfComputations
            << std::setw(13) << i % countOfComputations;
        for (size_t j = 0; j < results.getCountOfCols(); j++) {
            std::cout << std::setw(10) << results(i, j);
        }
        std::cout << std::endl;
    }
    std::cout << std::defaultfloat;
}

void Pipeline::execute() {
    for (size_t i = 0; i < this->pipelineSteps.getSize(); i++) {
        this->pipelineSteps[i].execute(*this);
    }
}

void Pipeline::addMetric(MetricBase* metric) {
    this->metrics.pushBack(metric);
}

void Pipeline::addFeature(FeatureBase* feature) {
    this->features.pushBack(feature);
}

void Pipeline::addSerialization(SerializationBase* serialization) {
    this->serializations.pushBack(serialization);
}

void Pipeline::addPipelineStep(PipelineStepBase* pipelineStep) {
    this->pipelineSteps.pushBack(pipelineStep);
}

void Pipeline::addDeserialization(DeserializationBase* deserialization) {
    this->deserializations.pushBack(deserialization);
}

void Pipeline::addComputation(ComputationBase* computation) {
    this->computations.pushBack(computation);
}

void Pipeline::load(const size_t deserializationIndex,
    PipelineDataType target) {
    const MyVector<uint8_t> data =
        this->deserializations[deserializationIndex].deserialize();

    switch (target) {
        case PipelineDataType::PipelineDataTrainQuestions: {
            this->trainQuestions = this->decodeQuestions(data);
            return;
        }
        case PipelineDataType::PipelineDataTrainLabels: {
            this->trainLabels =
                this->appendColumn(this->trainLabels, this->decodeLabels(data));
            return;
        }
        case PipelineDataType::PipelineDataTestQuestions: {
            this->testQuestions = this->decodeQuestions(data);
            return;
        }
        case PipelineDataType::PipelineDataTestLabels: {
            this->testLabels =
                this->appendColumn(this->testLabels, this->decodeLabels(data));
            return;
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}

void Pipeline::train() {
    if (this->features.isEmpty() || this->computations.isEmpty()) {
        throw std::runtime_error(
            "Pipeline needs at least one feature and one computation");
    }

    MyHeterogeneousVector<ComputationBase> newModels;
    for (size_t f = 0; f < this->features.getSize(); f++) {
        this->features[f].fit(this->trainQuestions);
        const MyMatrix<double> inputs =
            this->features[f].transformAll(this->trainQuestions);

        for (size_t c = 0; c < this->computations.getSize(); c++) {
            newModels.pushBack(this->computations[c]);
            newModels[newModels.getSize() - 1].train(inputs, this->trainLabels);
        }
    }

    this->models = std::move(newModels);
    this->predictions = MyVector<MyMatrix<size_t>>();
}

void Pipeline::test() {
    if (this->models.isEmpty()) {
        throw std::runtime_error("Pipeline is not trained");
    }

    if (this->metrics.isEmpty()) {
        throw std::runtime_error("Pipeline needs at least one metric");
    }

    const size_t countOfComputations = this->computations.getSize();
    const size_t countOfMetrics = this->metrics.getSize();
    const size_t countOfAxes = this->testLabels.getCountOfCols();

    MyVector<MyMatrix<size_t>> newPredictions(this->models.getSize());
    MyMatrix<double> results(this->models.getSize(),
        countOfAxes * countOfMetrics + 1);
    for (size_t f = 0; f < this->features.getSize(); f++) {
        const MyMatrix<double> inputs =
            this->features[f].transformAll(this->testQuestions);

        for (size_t c = 0; c < countOfComputations; c++) {
            const size_t modelIndex = f * countOfComputations + c;
            MyMatrix<size_t> modelPredictions =
                this->models[modelIndex].predictAll(inputs);

            if (modelPredictions.getCountOfRows()
                    != this->testLabels.getCountOfRows()
                || modelPredictions.getCountOfCols() != countOfAxes) {
                throw std::invalid_argument(
                    "Predictions must match the test labels");
            }

            for (size_t k = 0; k < countOfAxes; k++) {
                const MyVector<size_t> predictedAxis =
                    modelPredictions.getColumn(k);
                const MyVector<size_t> labelAxis =
                    this->testLabels.getColumn(k);

                for (size_t m = 0; m < countOfMetrics; m++) {
                    results(modelIndex, k * countOfMetrics + m) =
                        this->metrics[m].compute(predictedAxis, labelAxis);
                }
            }

            results(modelIndex, countOfAxes * countOfMetrics) =
                this->computeExactProfileRate(modelPredictions,
                    this->testLabels);
            newPredictions.pushBack(std::move(modelPredictions));
        }
    }

    this->predictions = std::move(newPredictions);
    this->printResults(results);
}

void Pipeline::save(const size_t serializationIndex,
    const size_t modelIndex, const size_t axis) {
    SerializationBase& serialization =
        this->serializations[serializationIndex];
    serialization.setData(this->encodePredictions(modelIndex, axis));
    serialization.serialize();
}
