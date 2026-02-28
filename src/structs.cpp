#pragma once
// get() вызывает function с аргументом некоторого параметра и получает два значения:
// параметр, который передастся в следующий вызов, значение для текущего параметра, которое вернет get()
template <typename X, typename Y>
struct ChangingParameter
{
    X x;
    std::pair<X, Y> (*function)(X);

    ChangingParameter(std::pair<X, Y> (*function)(X), X start_x)
    {
        this->x = start_x;
        this->function = function;
    }

    Y get()
    {
        auto [new_x, ret] = (*function)(x);
        this->x = new_x;
        return ret;
    }
};

// template <typename X, typename Y>
// struct ParameterChanger
// {
//     ChangingParameter<X, Y> parameter;
//     (void)(*set_function)(Y);
//     ParameterChanger(ChangingParameter<X, Y> parameter, (void)(*set_function)(Y))
//     {
//         this->parameter = parameter;
//         this->set_function = set_function;
//     }
// };

template <typename CP_X, typename CP_Y>
struct FunctionScope
{
    std::function<double(double)> function;
    sf::Color color;
    std::vector<ChangingParameter<CP_X, CP_Y>> changing_parameters;

    FunctionScope(std::function<double(double)> function, sf::Color color=sf::Color::White, std::vector<ChangingParameter<CP_X, CP_Y>> changing_parameters={})
    {
        this->function = function;
        this->color = color;
        this->changing_parameters = changing_parameters;
    }
};