#include "PmergeMe.hpp"
#include <cmath>
PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _vector(other._vector), _deque(other._deque) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
	if (this != &other) {
		_vector = other._vector;
		_deque = other._deque;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

static bool compareTaggedValue(const TaggedValue &left,
	const TaggedValue &right) {
	return left.value < right.value;
}

static std::vector<TaggedValue>::iterator findWinner(
	std::vector<TaggedValue> &values, std::size_t id) {
	for (std::vector<TaggedValue>::iterator it = values.begin();
		it != values.end(); ++it) {
		if (it->id == id)
			return it;
	}
	return values.end();
}

static std::deque<TaggedValue>::iterator findWinner(
	std::deque<TaggedValue> &values, std::size_t id) {
	for (std::deque<TaggedValue>::iterator it = values.begin();
		it != values.end(); ++it) {
		if (it->id == id)
			return it;
	}
	return values.end();
}

bool PmergeMe::isValidInput(int argc, char **argv) {
	_vector.clear();
	_deque.clear();
	if (argc < 2)
		return false;
	for (int i = 1; i < argc; i++) {
		std::istringstream stream(argv[i]);
		int nb;
		stream >> nb;
		if (stream.fail() || !stream.eof())
			return false;
		if (nb <= 0)
			return false;
		_vector.push_back(nb);
		_deque.push_back(nb);
	}
	return true;
}

void PmergeMe::sort(int argc, char **argv) {
	if (!isValidInput(argc, argv))
		throw std::runtime_error("Error");
	std::cout << "Before: ";
	for (std::vector<int>::const_iterator it = _vector.begin();
		it != _vector.end(); ++it) {
		std::cout << *it << " ";
	}
	std::cout << std::endl;
	std::size_t count = _vector.size();
	long long vectorStart = getTimestamp();
	sortVector();
	long long vectorEnd = getTimestamp();
	long long dequeStart = getTimestamp();
	sortDeque();
	long long dequeEnd = getTimestamp();
	std::cout << "After: ";
	for (std::vector<int>::const_iterator it = _vector.begin();
		it != _vector.end(); ++it) {
		std::cout << *it << " ";
	}
	std::cout << std::endl;
	std::cout << "Time to process a range of "
		<< count << " elements with std::vector : "
		<< vectorEnd - vectorStart << " us" << std::endl;
	std::cout << "Time to process a range of "
		<< count << " elements with std::deque : "
		<< dequeEnd - dequeStart << " us" << std::endl;
}

std::vector<std::size_t> PmergeMe::jacobsthalOrder(std::size_t count) const {
	std::vector<std::size_t> order;
	if (count == 0)
		return order;
	std::vector<bool> used(count, false);
	order.push_back(0);
	used[0] = true;
	std::size_t jPrev = 1;
	std::size_t jCurr = 3;
	while (order.size() < count) {
		std::size_t high = (jCurr > count) ? count :jCurr;
		std::size_t low = (jPrev > count) ? count : jPrev;
		for (std::size_t k = high; k > low; k--) {
			std::size_t idx = k - 1;
			if (idx < count && !used[idx]) {
				order.push_back(idx);
				used[idx] = true;
			}
		}
		std::size_t next = jCurr + 2 * jPrev;
		jPrev = jCurr;
		jCurr = next;
	}
	return order;
}

void PmergeMe::sortTaggedVector(std::vector<TaggedValue> &values) {
	if (values.size() < 2)
		return ;
	std::vector<TaggedValue> winners;
	std::vector<Pair> pending;
	bool hasOdd = (values.size() % 2 != 0);
	TaggedValue odd;
	for (std::size_t i = 0; i + 1 < values.size(); i += 2) {
		TaggedValue first = values[i];
		TaggedValue second = values[i + 1];
		TaggedValue winner = (first.value >= second.value) ? first : second;
		TaggedValue loser = (first.value >= second.value) ? second : first;
		Pair pair;
		pair.smaller = loser.value;
		pair.larger = winner.value;
		pair.smallerId = loser.id;
		pair.largerId = winner.id;
		pending.push_back(pair);
		winner.winner = true;
		winners.push_back(winner);
	}
	if (hasOdd)
		odd = values.back();
	sortTaggedVector(winners);
	values = winners;
	std::vector<Pair> orderedPending;
	for (std::vector<TaggedValue>::const_iterator value = values.begin();
		value != values.end(); ++value) {
		for (std::vector<Pair>::const_iterator pair = pending.begin();
			pair != pending.end(); ++pair) {
			if (pair->largerId == value->id) {
				orderedPending.push_back(*pair);
				break;
			}
		}
	}
	std::vector<std::size_t> order = jacobsthalOrder(orderedPending.size());
	for (std::size_t i = 0; i < order.size(); ++i) {
		Pair const &pair = orderedPending[order[i]];
		std::vector<TaggedValue>::iterator bound = findWinner(values, pair.largerId);
		TaggedValue loser;
		loser.value = pair.smaller;
		loser.id = pair.smallerId;
		loser.winner = false;
		std::vector<TaggedValue>::iterator position =
			std::lower_bound(values.begin(), bound, loser, compareTaggedValue);
		values.insert(position, loser);
	}
	if (hasOdd) {
		std::vector<TaggedValue>::iterator position =
			std::lower_bound(values.begin(), values.end(), odd, compareTaggedValue);
		values.insert(position, odd);
	}
}

void PmergeMe::sortTaggedDeque(std::deque<TaggedValue> &values) {
	if (values.size() < 2)
		return ;
	std::deque<TaggedValue> winners;
	std::vector<Pair> pending;
	bool hasOdd = (values.size() % 2 != 0);
	TaggedValue odd;
	for (std::size_t i = 0; i + 1 < values.size(); i += 2) {
		TaggedValue first = values[i];
		TaggedValue second = values[i + 1];
		TaggedValue winner = (first.value >= second.value) ? first : second;
		TaggedValue loser = (first.value >= second.value) ? second : first;
		Pair pair;
		pair.smaller = loser.value;
		pair.larger = winner.value;
		pair.smallerId = loser.id;
		pair.largerId = winner.id;
		pending.push_back(pair);
		winner.winner = true;
		winners.push_back(winner);
	}
	if (hasOdd)
		odd = values.back();
	sortTaggedDeque(winners);
	values = winners;
	std::vector<Pair> orderedPending;
	for (std::deque<TaggedValue>::const_iterator value = values.begin();
		value != values.end(); ++value) {
		for (std::vector<Pair>::const_iterator pair = pending.begin();
			pair != pending.end(); ++pair) {
			if (pair->largerId == value->id) {
				orderedPending.push_back(*pair);
				break;
			}
		}
	}
	std::vector<std::size_t> order = jacobsthalOrder(orderedPending.size());
	for (std::size_t i = 0; i < order.size(); ++i) {
		Pair const &pair = orderedPending[order[i]];
		std::deque<TaggedValue>::iterator bound = findWinner(values, pair.largerId);
		TaggedValue loser;
		loser.value = pair.smaller;
		loser.id = pair.smallerId;
		loser.winner = false;
		std::deque<TaggedValue>::iterator position =
			std::lower_bound(values.begin(), bound, loser, compareTaggedValue);
		values.insert(position, loser);
	}
	if (hasOdd) {
		std::deque<TaggedValue>::iterator position =
			std::lower_bound(values.begin(), values.end(), odd, compareTaggedValue);
		values.insert(position, odd);
	}
}

void PmergeMe::sortVector() {
	std::vector<TaggedValue> values;
	for (std::size_t i = 0; i < _vector.size(); ++i) {
		TaggedValue value;
		value.value = _vector[i];
		value.id = i;
		value.winner = true;
		values.push_back(value);
	}
	sortTaggedVector(values);
	_vector.clear();
	for (std::vector<TaggedValue>::const_iterator it = values.begin();
		it != values.end(); ++it)
		_vector.push_back(it->value);
}

void PmergeMe::sortDeque() {
	std::deque<TaggedValue> values;
	for (std::size_t i = 0; i < _deque.size(); ++i) {
		TaggedValue value;
		value.value = _deque[i];
		value.id = i;
		value.winner = true;
		values.push_back(value);
	}
	sortTaggedDeque(values);
	_deque.clear();
	for (std::deque<TaggedValue>::const_iterator it = values.begin();
		it != values.end(); ++it)
		_deque.push_back(it->value);
}

long long PmergeMe::getTimestamp() const {
	struct timeval time;
	gettimeofday(&time, NULL);
	return (static_cast<long long>(time.tv_sec) * 1000000 + time.tv_usec);
}