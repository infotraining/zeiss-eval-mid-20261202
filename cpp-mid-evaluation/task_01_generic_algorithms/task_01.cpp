#include "task_01.hpp"

#include <string>

template <typename T>
void ValueSeries<T>::add(const T& value)
{
    _values.push_back(value);
}

template <typename T>
std::size_t ValueSeries<T>::size() const
{
    return _values.size();
}

template <typename T>
const std::vector<T>& ValueSeries<T>::values() const
{
    return _values;
}

// template <typename T>
// void ValueSeries<T>::emplace(std::size_t count, const T& value)
// {
//     if constexpr (std::is_same_v<T, std::string>)
//     {
//         const char fill = value.empty() ? '\0' : value.front();
//         _values.emplace_back(count, fill);
//         return;
//     }

//     for (std::size_t i = 0; i < count; ++i)
//     {
//         _values.push_back(value);
//     }
// }

template class ValueSeries<int>;
template class ValueSeries<double>;
template class ValueSeries<std::string>;