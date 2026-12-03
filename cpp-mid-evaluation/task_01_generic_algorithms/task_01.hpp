#pragma once

#include <functional>
#include <string>
#include <type_traits>
#include <vector>

inline namespace ej1
{

template <typename T>
class ValueSeries
{
public:
    void add(const T& value);

    std::size_t size() const;

    const std::vector<T>& values() const;

    // void emplace(std::size_t count, const T& value); // ej1

    // solution - kp
    template <typename... Args>
    void emplace(Args&&... args)
    {
        _values.emplace_back(std::forward<Args>(args)...);
    }

private:
    std::vector<T> _values;
};

extern template class ValueSeries<int>;
extern template class ValueSeries<double>;
extern template class ValueSeries<std::string>;

template <typename InputRange, typename Predicate, typename Transform>
std::vector<std::invoke_result_t<Transform, const typename InputRange::value_type&>> filter_transform(const InputRange& input, Predicate predicate, Transform transform)
{
    using OutputType = std::invoke_result_t<Transform, const typename InputRange::value_type&>;

    std::vector<OutputType> output;

    for (const auto& value : input)
    {
        if (predicate(value))
        {
            output.push_back(transform(value));
        }
    }

    return output;
}

}