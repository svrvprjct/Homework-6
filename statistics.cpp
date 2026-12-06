#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>
#include <string>

class IStatistics {
public:
	virtual ~IStatistics() {}

	virtual void update(double next) = 0;
	virtual double eval() const = 0;
	virtual const char * name() const = 0;
};

class Min : public IStatistics {
public:
	Min() : m_min{std::numeric_limits<double>::max()} {
	}

	void update(double next) override {
		if (next < m_min) {
			m_min = next;
		}
	}

	double eval() const override {
		return m_min;
	}

	const char * name() const override {
		return "min";
	}

private:
	double m_min;
};

class Max : public IStatistics {
public:
	Max() : m_max{std::numeric_limits<double>::lowest()} {
	}

	void update(double next) override {
		if (next > m_max) {
			m_max = next;
		}
	}

	double eval() const override {
		return m_max;
	}

	const char * name() const override {
		return "max";
	}

private:
	double m_max;
};

class Mean : public IStatistics {
public:
	Mean() : m_sum{0}, m_count{0} {
	}

	void update(double next) override {
		m_sum += next;
		++m_count;
	}

	double eval() const override {
		return m_sum / m_count;
	}

	const char * name() const override {
		return "mean";
	}

private:
	double m_sum;
	size_t m_count;
};

class StdDev : public IStatistics {
public:
	StdDev() : m_mean{}, m_sum_squares{0}, m_count{0} {
	}

	void update(double next) override {
		m_mean.update(next);
		m_sum_squares += next * next;
		++m_count;
	}

	double eval() const override {
		if (m_count < 2) {
			return 0;
		}
		double mean = m_mean.eval();
		double variance = (m_sum_squares / m_count) - (mean * mean);
		return std::sqrt(variance);
	}

	const char * name() const override {
		return "stddev";
	}

private:
	Mean m_mean;
	double m_sum_squares;
	size_t m_count;
};

class Pct : public IStatistics {
public:
	Pct(double percentile)
		: m_percentile(percentile),
		m_name("pct" + std::to_string(static_cast<int>(percentile * 100))),
		values{} {}

	void update(double next) override {
		values.push_back(next);
	}

	double eval() const override {
		if (values.empty()) {
			return 0;
		}
		auto sorted = values;
		std::sort(sorted.begin(), sorted.end());
		size_t index = static_cast<size_t>(m_percentile * sorted.size());
		return sorted[index];
	}

	const char * name() const override {
		return m_name.c_str();
	}

private:
	double m_percentile;
	std::string m_name;
	std::vector<double> values;
};

class Pct90 : public Pct {
public:
	Pct90() : Pct(0.9) {
	}
};

class Pct95 : public Pct {
public:
	Pct95() : Pct(0.95) {
	}
};

int main() {

	const size_t statistics_count = 6;
	IStatistics *statistics[statistics_count];

	statistics[0] = new Min{};
	statistics[1] = new Max{};
	statistics[2] = new Mean{};
	statistics[3] = new StdDev{};
	statistics[4] = new Pct90{};
	statistics[5] = new Pct95{};

	double val = 0;
	while (std::cin >> val) {
		for (size_t i = 0; i < statistics_count; ++i) {
			statistics[i]->update(val);
		}
	}

	// Handle invalid input data
	if (!std::cin.eof() && !std::cin.good()) {
		std::cerr << "Invalid input data\n";
		return 1;
	}

	// Print results if any
	for (size_t i = 0; i < statistics_count; ++i) {
		std::cout << statistics[i]->name() << " = " << statistics[i]->eval() << std::endl;
	}

	// Clear memory - delete all objects created by new
	for (size_t i = 0; i < statistics_count; ++i) {
		delete statistics[i];
	}

    // Очищаем остаток строки в буфере ввода, если он есть
    // Не закрываем консоль сразу, чтобы пользователь успел увидеть результат
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
    return 0;
}