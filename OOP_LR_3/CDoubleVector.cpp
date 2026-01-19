#include "CDoubleVector.h"
#include <stdexcept>
#include <cmath>
#include <limits>

CDoubleVector::CDoubleVector()
    : m_data(nullptr), m_size(0) {
}

CDoubleVector::CDoubleVector(size_t size)
    : m_data(nullptr), m_size(0)
{
    Init(size);
}

CDoubleVector::CDoubleVector(const CDoubleVector& other)
    : m_data(nullptr), m_size(0)
{
    copyFrom(other);
}

CDoubleVector::~CDoubleVector() {
    clear();
}

void CDoubleVector::Init(size_t size) {
    clear();
    if (size == 0) return;

    m_data = new double[size];
    m_size = size;

    for (size_t i = 0; i < m_size; ++i)
        m_data[i] = 0.0;
}

void CDoubleVector::clear() {
    if (m_data) {
        delete[] m_data;
        m_data = nullptr;
    }
    m_size = 0;
}

size_t CDoubleVector::getSize() const {
    return m_size;
}

double CDoubleVector::get(size_t i) const {
    if (i >= m_size)
        throw std::out_of_range("Індекс виходить за межі масиву (get)");
    return m_data[i];
}

void CDoubleVector::set(size_t i, double value) {
    if (i >= m_size)
        throw std::out_of_range("Індекс виходить за межі масиву (set)");
    m_data[i] = value;
}

double CDoubleVector::getMin() const {
    if (m_size == 0)
        throw std::runtime_error("Вектор порожній (getMin)");

    double mn = std::numeric_limits<double>::infinity();
    for (size_t i = 0; i < m_size; ++i)
        if (m_data[i] < mn) mn = m_data[i];

    return mn;
}

double CDoubleVector::getMax() const {
    if (m_size == 0)
        throw std::runtime_error("Вектор порожній (getMax)");

    double mx = -std::numeric_limits<double>::infinity();
    for (size_t i = 0; i < m_size; ++i)
        if (m_data[i] > mx) mx = m_data[i];

    return mx;
}

double CDoubleVector::average() const {
    if (m_size == 0)
        throw std::runtime_error("Вектор порожній (average)");

    double sum = 0.0;
    for (size_t i = 0; i < m_size; ++i)
        sum += m_data[i];

    return sum / m_size;
}

void CDoubleVector::copyFrom(const CDoubleVector& other) {
    clear();

    if (other.m_size == 0)
        return;

    m_size = other.m_size;
    m_data = new double[m_size];

    for (size_t i = 0; i < m_size; ++i)
        m_data[i] = other.m_data[i];
}

double CDoubleVector::calculate() const {
    if (m_size == 0)
        throw std::runtime_error("Вектор порожній, обчислення неможливе.");

    double sumNumerator = 0.0;
    double sumDenominator = 0.0;

    for (size_t i = 0; i < m_size; ++i) {
        double a = m_data[i];

        // |sin(a)|^(sin(a))
        double term1 = std::pow(std::fabs(std::sin(a)), std::sin(a));

        // |cos(a)|^(cos(a))
        double term2 = std::pow(std::fabs(std::cos(a)), std::cos(a));

        sumNumerator += (term1 + term2);

        // sin?(a^(sin(a)))
        double inner = std::pow(a, std::sin(a));
        double sinInner = std::sin(inner);
        sumDenominator += sinInner * sinInner;
    }

    if (sumNumerator <= 0)
        throw std::runtime_error("Помилка: логарифм неможливо обчислити (чисельник ? 0).");

    double S = std::log(sumNumerator) / (3.0 * sumDenominator);
    return S;
}