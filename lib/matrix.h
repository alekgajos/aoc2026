#include <array>
#include <cstring>
#include <iostream>
#include <iterator>
#include <mdspan>
#include <ranges>
#include <span>
#include <sstream>
#include <vector>

#define MAXLL 256

using namespace std;

template <typename T> class row_iterator {
public:
  using iterator_concept  = std::random_access_iterator_tag;
  using iterator_category = std::random_access_iterator_tag;
  using value_type        = std::span<T>;
  using difference_type   = std::ptrdiff_t;

  row_iterator() = default;
  row_iterator(T *data, difference_type ncols, difference_type row)
      : data_(data), ncols_(ncols), row_(row) {}

  value_type operator*() const {
    return {data_ + row_ * ncols_, static_cast<size_t>(ncols_)};
  }
  value_type operator[](difference_type n) const { return *(*this + n); }

  row_iterator &operator++() { ++row_; return *this; }
  row_iterator operator++(int) { auto tmp = *this; ++row_; return tmp; }
  row_iterator &operator--() { --row_; return *this; }
  row_iterator operator--(int) { auto tmp = *this; --row_; return tmp; }
  row_iterator &operator+=(difference_type n) { row_ += n; return *this; }
  row_iterator &operator-=(difference_type n) { row_ -= n; return *this; }
  row_iterator operator+(difference_type n) const {
    return {data_, ncols_, row_ + n};
  }
  row_iterator operator-(difference_type n) const {
    return {data_, ncols_, row_ - n};
  }
  friend row_iterator operator+(difference_type n, const row_iterator &it) {
    return it + n;
  }
  difference_type operator-(const row_iterator &rhs) const {
    return row_ - rhs.row_;
  }

  bool operator==(const row_iterator &) const = default;
  auto operator<=>(const row_iterator &) const = default;

private:
  T *data_ = nullptr;
  difference_type ncols_ = 0;
  difference_type row_ = 0;
};

template <typename T> class column_iterator {
public:
  using iterator_concept  = std::random_access_iterator_tag;
  using iterator_category = std::random_access_iterator_tag;
  using value_type        = std::remove_cv_t<T>;
  using difference_type   = std::ptrdiff_t;
  using reference         = T &;
  using pointer           = T *;

  column_iterator() = default;
  column_iterator(T *data, difference_type stride, difference_type index)
      : data_(data), stride_(stride), index_(index) {}

  reference operator*() const { return data_[index_ * stride_]; }
  reference operator[](difference_type n) const {
    return data_[(index_ + n) * stride_];
  }
  pointer operator->() const { return data_ + index_ * stride_; }

  column_iterator &operator++() { ++index_; return *this; }
  column_iterator operator++(int) { auto tmp = *this; ++index_; return tmp; }
  column_iterator &operator--() { --index_; return *this; }
  column_iterator operator--(int) { auto tmp = *this; --index_; return tmp; }
  column_iterator &operator+=(difference_type n) { index_ += n; return *this; }
  column_iterator &operator-=(difference_type n) { index_ -= n; return *this; }
  column_iterator operator+(difference_type n) const {
    return {data_, stride_, index_ + n};
  }
  column_iterator operator-(difference_type n) const {
    return {data_, stride_, index_ - n};
  }
  friend column_iterator operator+(difference_type n,
                                   const column_iterator &it) {
    return it + n;
  }
  difference_type operator-(const column_iterator &rhs) const {
    return index_ - rhs.index_;
  }

  bool operator==(const column_iterator &) const = default;
  auto operator<=>(const column_iterator &) const = default;

private:
  T *data_ = nullptr;
  difference_type stride_ = 0;
  difference_type index_ = 0;
};

template <typename T>
class column_view : public std::ranges::view_interface<column_view<T>> {
public:
  using iterator        = column_iterator<T>;
  using difference_type = std::ptrdiff_t;

  column_view() = default;
  column_view(T *data, difference_type stride, difference_type size)
      : data_(data), stride_(stride), size_(size) {}

  iterator begin() const { return {data_, stride_, 0}; }
  iterator end() const { return {data_, stride_, size_}; }
  T &operator[](difference_type i) const { return data_[i * stride_]; }
  difference_type size() const { return size_; }
  bool empty() const { return size_ == 0; }

private:
  T *data_ = nullptr;
  difference_type stride_ = 0;
  difference_type size_ = 0;
};

template <typename T> class col_iterator {
public:
  using iterator_concept  = std::random_access_iterator_tag;
  using iterator_category = std::random_access_iterator_tag;
  using value_type        = column_view<T>;
  using difference_type   = std::ptrdiff_t;

  col_iterator() = default;
  col_iterator(T *data, difference_type stride, difference_type size,
               difference_type index)
      : data_(data), stride_(stride), size_(size), index_(index) {}

  value_type operator*() const { return {data_ + index_, stride_, size_}; }
  value_type operator[](difference_type n) const { return *(*this + n); }

  col_iterator &operator++() { ++index_; return *this; }
  col_iterator operator++(int) { auto tmp = *this; ++index_; return tmp; }
  col_iterator &operator--() { --index_; return *this; }
  col_iterator operator--(int) { auto tmp = *this; --index_; return tmp; }
  col_iterator &operator+=(difference_type n) { index_ += n; return *this; }
  col_iterator &operator-=(difference_type n) { index_ -= n; return *this; }
  col_iterator operator+(difference_type n) const {
    return {data_, stride_, size_, index_ + n};
  }
  col_iterator operator-(difference_type n) const {
    return {data_, stride_, size_, index_ - n};
  }
  friend col_iterator operator+(difference_type n, const col_iterator &it) {
    return it + n;
  }
  difference_type operator-(const col_iterator &rhs) const {
    return index_ - rhs.index_;
  }

  bool operator==(const col_iterator &) const = default;
  auto operator<=>(const col_iterator &) const = default;

private:
  T *data_ = nullptr;
  difference_type stride_ = 0;
  difference_type size_ = 0;
  difference_type index_ = 0;
};

template <typename T>
class row_range : public std::ranges::view_interface<row_range<T>> {
public:
  using difference_type = std::ptrdiff_t;

  row_range() = default;
  row_range(T *data, difference_type nrows, difference_type ncols)
      : data_(data), nrows_(nrows), ncols_(ncols) {}

  row_iterator<T> begin() const { return {data_, ncols_, 0}; }
  row_iterator<T> end() const { return {data_, ncols_, nrows_}; }
  std::span<T> operator[](difference_type i) const {
    return {data_ + i * ncols_, static_cast<size_t>(ncols_)};
  }
  difference_type size() const { return nrows_; }
  bool empty() const { return nrows_ == 0; }

private:
  T *data_ = nullptr;
  difference_type nrows_ = 0;
  difference_type ncols_ = 0;
};

template <typename T>
class col_range : public std::ranges::view_interface<col_range<T>> {
public:
  using difference_type = std::ptrdiff_t;

  col_range() = default;
  col_range(T *data, difference_type nrows, difference_type ncols)
      : data_(data), nrows_(nrows), ncols_(ncols) {}

  col_iterator<T> begin() const { return {data_, ncols_, nrows_, 0}; }
  col_iterator<T> end() const { return {data_, ncols_, nrows_, ncols_}; }
  column_view<T> operator[](difference_type i) const {
    return {data_ + i, ncols_, nrows_};
  }
  difference_type size() const { return ncols_; }
  bool empty() const { return ncols_ == 0; }

private:
  T *data_ = nullptr;
  difference_type nrows_ = 0;
  difference_type ncols_ = 0;
};

template <typename T>
inline constexpr bool std::ranges::enable_borrowed_range<row_range<T>> = true;
template <typename T>
inline constexpr bool std::ranges::enable_borrowed_range<col_range<T>> = true;
template <typename T>
inline constexpr bool std::ranges::enable_borrowed_range<column_view<T>> = true;

template <typename T> class Matrix {

public:
  Matrix(int nrows_p, int ncols_p, std::vector<T> &p_data)
      : nrows_(nrows_p), ncols_(ncols_p), data_(std::move(p_data)) {}
  Matrix(int nrows_p, int ncols_p, std::vector<T> &&p_data)
      : nrows_(nrows_p), ncols_(ncols_p), data_(std::move(p_data)) {}

  operator string() const {
    stringstream ss;

    auto span = mdspan(data_.data(), nrows_, ncols_);

    for (int row = 0; row < nrows_; row++) {
      for (int col = 0; col < ncols_; col++) {

        ss << span[row, col];
      }
      ss << std::endl;
    }

    return ss.str();
  }

  auto rows() { return row_range<T>(data_.data(), nrows_, ncols_); }
  auto rows() const { return row_range<const T>(data_.data(), nrows_, ncols_); }
  auto cols() { return col_range<T>(data_.data(), nrows_, ncols_); }
  auto cols() const { return col_range<const T>(data_.data(), nrows_, ncols_); }

  T &operator[](int row, int col) {
    return mdspan(data_.data(), nrows_, ncols_)[row, col];
  }
  const T &operator[](int row, int col) const {
    return mdspan(data_.data(), nrows_, ncols_)[row, col];
  }

  int nrows() const { return nrows_; }
  int ncols() const { return ncols_; }

private:
  int nrows_;
  int ncols_;
  std::vector<T> data_;
};

template <typename T> Matrix<T> read_matrix(std::istream &is) {

  std::vector<T> data;
  std::array<T, MAXLL> line{};

  int line_length = 0;
  int row_count = 0;

  while (true) {
    is.getline(line.data(), MAXLL);
    if (!is) {
      break;
    }
    int len = static_cast<int>(std::strlen(line.data()));
    if (line_length > 0 && len != line_length) {
      break;
    }
    line_length = len;
    row_count++;
    data.insert(data.end(), line.begin(), line.begin() + len);
  }

  return Matrix(row_count, line_length, data);
}
