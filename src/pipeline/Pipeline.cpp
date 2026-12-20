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
    // splitting the bytes into questions on every new line
    for (size_t i = 0; i < data.getSize(); i++) {
        if (data[i] == 0) {
            throw std::runtime_error("Question data contains a zero byte");
        }

        if (data[i] != newLine) {
            question.pushBack((char)data[i]);
        }

        // closing the question on a new line or at the end, skipping empty ones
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
    // turning every byte into the label of one example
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
    // allowing any size only for the first axis
    if (countOfCols > 0 && labels.getCountOfRows() != column.getSize()) {
        throw std::invalid_argument("Label axes must have the same size");
    }

    // copying the old axes and adding the new one as the last column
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
    // storing every prediction of the axis as one byte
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
    // counting the examples with every axis predicted correctly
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

    // printing the header with one column per axis and metric
    std::cout << std::setw(6) << "model" << std::setw(9) << "feature"
        << std::setw(13) << "computation";
    for (size_t k = 0; k < countOfAxes; k++) {
        for (size_t m = 0; m < countOfMetrics; m++) {
            std::cout << std::setw(6) << "axis " << k << " m" << m;
        }
    }
    std::cout << std::setw(10) << "exact" << std::endl;

    // printing one row per model with four decimals
    std::cout << std::fixed << std::setprecision(4);
    for (size_t i = 0; i < results.getCountOfRows(); i++) {
        // getting the feature and the computation back from the model index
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

    // decoding the bytes as questions or as a new label axis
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

    // training new models so a failure keeps the old ones
    MyHeterogeneousVector<ComputationBase> newModels;
    for (size_t f = 0; f < this->features.getSize(); f++) {
        // fitting every feature on the train questions
        this->features[f].fit(this->trainQuestions);
        const MyMatrix<double> inputs =
            this->features[f].transformAll(this->trainQuestions);

        // training a copy of every computation on the feature
        // so model index is feature * countOfComputations + computation
        for (size_t c = 0; c < this->computations.getSize(); c++) {
            newModels.pushBack(this->computations[c]);
            newModels[newModels.getSize() - 1].train(inputs, this->trainLabels);
        }
    }

    this->models = std::move(newModels);
    // clearing the old predictions since they belong to the old models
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

    // keeping one row per model with axis * countOfMetrics + metric columns
    // and the exact profile rate in the last column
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

            // checking that every test example and axis is predicted
            if (modelPredictions.getCountOfRows()
                    != this->testLabels.getCountOfRows()
                || modelPredictions.getCountOfCols() != countOfAxes) {
                throw std::invalid_argument(
                    "Predictions must match the test labels");
            }

            // computing every metric on every axis separately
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

            // comparing whole profiles for the last column
            results(modelIndex, countOfAxes * countOfMetrics) =
                this->computeExactProfileRate(modelPredictions,
                    this->testLabels);
            newPredictions.pushBack(std::move(modelPredictions));
        }
    }

    // keeping the predictions so they can be saved later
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
