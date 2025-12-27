// Dynamic_Array.h : включаемый файл для стандартных системных включаемых файлов
// или включаемые файлы для конкретного проекта.

#pragma once

#include <iostream>
#include <cstdlib>
#include <cassert>
#include <exception>
#include <utility>

template<typename T>
class Array final {
public:
	Array() :
		length_{ 0 }, capacity_{ 8 } {
		buf_ = static_cast<T*>(malloc(capacity_ * sizeof(T)));
	}

	explicit Array(int capacity) :
		length_{ 0 }, capacity_{ capacity } {
		buf_ = static_cast<T*>(malloc(capacity_ * sizeof(T)));
	}

	Array(const Array& other)
		:length_(0), capacity_(other.capacity_)
	{
		buf_ = static_cast<T*>(malloc(capacity_ * sizeof(T)));
		for (int i = 0; i < other.length_; i++) {
			new(buf_ + i) T(other.buf_[i]);
			length_++;
		}
	}

	Array(Array&& other) noexcept :
		buf_(other.buf_), capacity_(other.capacity_), length_(other.length_)
	{
		other.buf_ = nullptr;
		other.length_ = 0;
		other.capacity_ = 8;
	}

	Array& operator=(const Array& other)
	{
		if (this == &other) {
			return *this;
		}
		Array tmp(other);
		std::swap(buf_, tmp.buf_);
		std::swap(length_, tmp.length_);
		std::swap(capacity_, tmp.capacity_);

		return *this;
	}

	Array& operator=(Array&& other)
	{
		if (this == &other) {
			return *this;
		}
		if (buf_) {
			for (int i = 0; i < length_; i++) {
				buf_[i].~T();
			}
			free(buf_);
		}
		buf_ = other.buf_;
		length_ = other.length_;
		capacity_ = other.capacity_;
		other.buf_ = nullptr;
		other.length_ = 0;
		other.capacity_ = 8;
		return *this;
	}

	~Array() {
		if (buf_) {
			for (int i = 0; i < length_; i++) {
				buf_[i].~T();
			}
			free(buf_);
		}
	}



	int insert(const T& value) {
		if (capacity_ == 0) {
			capacity_ = 8;
		}
		if (length_ == capacity_) {
			capacity_ = capacity_ * 2;
			T* p = static_cast<T*>(malloc(capacity_ * sizeof(T)));
			for (int i = 0; i < length_; i++) {
				new (p + i) T(std::move(buf_[i]));
				buf_[i].~T();
			}
			free(buf_);
			buf_ = p;
		}

		new (buf_ + length_) T(value);
		return length_++;
	}

	int insert(int index, const T& value) {
		assert(index >= 0 && index <= length_);
		if (capacity_ == 0) {
			capacity_ = 8;
		}
		if (length_ == capacity_) {
			capacity_ = capacity_ * 2;
			T* p = static_cast<T*>(malloc(capacity_ * sizeof(T)));
			for (int i = 0; i < length_; i++) {
				new (p + i) T(std::move(buf_[i]));
				buf_[i].~T();
			}
			free(buf_);
			buf_ = p;
		}
		for (int i = length_; i > index; i--) {
			new (buf_ + i) T(std::move(buf_[i - 1]));
			buf_[i - 1].~T();
		}
		new (buf_ + index) T(value);
		return index;
	}

	void remove(int index) {
		assert(index >= 0 && index < length_);
		for (int i = index; i < length_; i++) {
			buf_[i].~T();
			new (buf_ + i) T(std::move(buf_[i + 1]));
		}
		buf_[--length_].~T();
	}

	const T& operator[](int index) const {
		assert(index >= 0 && index < length_);
		return buf_[index];
	}

	T& operator[](int index) {
		assert(index >= 0 && index < length_);
		return buf_[index];
	}

	int size() const {
		return length_;
	}

	class Iterator {
	public:
		Iterator(T* current, T* begin, T* end, int step) :
			current_(current), begin_(begin), end_(end), step_(step) {
		}

		const T& get() const {
			return *current_;
		}

		void set(const T& value) {
			*current_ = value;
		}

		void next() {
			if (current_) {
				current_ = current_ + step_;
			}
		}

		bool hasNext() const {
			if (step_ > 0) {
				return current_ + 1 < end_;
			}
			else {
				return current_ - 1 >= begin_;
			}
		}


	private:
		T* current_;
		T* begin_;
		T* end_;
		int step_;
	};

	class ConstIterator {
	public:
		ConstIterator(const T* current, const T* begin, const T* end, const int step) :
			current_(current), begin_(begin), end_(end), step_(step) {
		}

		const T& get() const {
			return *current_;
		}

		void next() {
			if (current_) {
				current_ = current_ + step_;
			}
		}

		bool hasNext() const {
			if (step_ > 0) {
				return current_ + 1 < end_;
			}
			else {
				return current_ - 1 >= begin_;
			}
		}


	private:
		const T* current_;
		const T* begin_;
		const T* end_;
		const int step_;
	};

	Iterator iterator() {
		if (length_ == 0) {
			return Iterator(nullptr, buf_, buf_, +1);
		}
		return Iterator(buf_, buf_, buf_ + length_, +1);
	}

	ConstIterator iterator() const {
		if (length_ == 0) {
			return ConstIterator(nullptr, buf_, buf_, +1);
		}
		return ConstIterator(buf_, buf_, buf_ + length_, +1);
	}

	Iterator reverseIterator() {
		if (length_ == 0) {
			return Iterator(nullptr, buf_, buf_, -1);
		}
		return Iterator(buf_ + length_ - 1, buf_, buf_ + length_, -1);
	}

	ConstIterator reverseIterator() const {
		if (length_ == 0) {
			return ConstIterator(nullptr, buf_, buf_, -1);
		}
		return ConstIterator(buf_ + length_ - 1, buf_, buf_ + length_, -1);
	}

private:
	T* buf_;
	int length_;
	int capacity_;

};





