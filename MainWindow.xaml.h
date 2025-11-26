#pragma once

#include "pch.h"
#include "MainWindow.g.h"

namespace winrt::Kurs::implementation
{
    // Перечисление типов скидок
    enum class DiscountType {
        None,
        Percentage,     // Процентная скидка
        FixedAmount,    // Фиксированная сумма
        BuyXGetY        // Акция "3 по цене 2"
    };

    struct Discount {
        DiscountType Type = DiscountType::None;
        double Value = 0.0; // Для Percentage - процент, для FixedAmount - сумма, для BuyXGetY - количество
        std::wstring Description;
        std::wstring Category; // Для категорийных скидок
    };

    struct Product
    {
        std::wstring Name;
        double Price;
        int Quantity;
        std::wstring Category;

        Product() : Name(L""), Price(0.0), Quantity(0), Category(L"") {}
        Product(std::wstring name, double price, int quantity, std::wstring category = L"")
            : Name(name), Price(price), Quantity(quantity), Category(category) {
        }

        double GetTotalPrice() const {
            return Price * Quantity;
        }

        void IncreaseQuantity(int amount = 1) {
            if (amount > 0) {
                Quantity += amount;
            }
        }

        void DecreaseQuantity(int amount = 1) {
            if (amount > 0 && Quantity >= amount) {
                Quantity -= amount;
            }
        }
    };

    // Динамический массив для хранения товаров
    template<typename T>
    class DynamicArray
    {
    private:
        T* _items;
        int _count;
        int _capacity;

        void Resize(int newCapacity)
        {
            T* newArray = new T[newCapacity];
            for (int i = 0; i < _count; i++)
            {
                newArray[i] = _items[i];
            }
            delete[] _items;
            _items = newArray;
            _capacity = newCapacity;
        }

    public:
        DynamicArray() : _items(new T[4]), _count(0), _capacity(4) {}

        ~DynamicArray()
        {
            delete[] _items;
        }

        int Count() const { return _count; }
        int Capacity() const { return _capacity; }

        void Add(const T& item)
        {
            if (_count == _capacity)
            {
                Resize(_capacity * 2);
            }
            _items[_count] = item;
            _count++;
        }

        void RemoveAt(int index)
        {
            if (index < 0 || index >= _count)
                return;

            for (int i = index; i < _count - 1; i++)
            {
                _items[i] = _items[i + 1];
            }
            _count--;
        }

        T& operator[](int index)
        {
            return _items[index];
        }

        const T& operator[](int index) const
        {
            return _items[index];
        }

        void Clear()
        {
            _count = 0;
        }
    };

    struct MainWindow : MainWindowT<MainWindow>
    {
        MainWindow();

        // Обязательные методы из интерфейса
        int32_t MyProperty();
        void MyProperty(int32_t value);

        void OnNavigationViewItemInvoked(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::Controls::NavigationViewItemInvokedEventArgs const& args);

        // Обработчики событий
        void IncreaseQuantity_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void DecreaseQuantity_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void RemoveProduct_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void ConfirmOrder_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        // Обработчики для скидок
        void Apply10PercentDiscount_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void Apply20PercentDiscount_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void ApplyFixedDiscount_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void ApplyBuy2Get1Discount_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void ClearDiscounts_Click(winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        DynamicArray<Product> shoppingCart;
        DynamicArray<Discount> activeDiscounts;
        double discountAmount = 0.0;

        void InitializeCart();
        void UpdateCartDisplay();
        void UpdateSummary();
        void UpdateHeaderQuantity();
        void CalculateDiscounts();
        double CalculateProductDiscount(const Product& product);
    };
}

namespace winrt::Kurs::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}