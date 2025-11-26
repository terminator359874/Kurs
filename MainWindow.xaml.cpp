#include "pch.h"
#include "MainWindow.xaml.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Media;
using namespace Microsoft::UI::Xaml::Shapes;

// Вспомогательная функция для форматирования цены
std::wstring FormatPrice(double price) {
    std::wstring priceStr = std::to_wstring((int)price);

    // Добавляем пробелы для разделения тысяч
    int length = priceStr.length();
    if (length > 3) {
        priceStr.insert(length - 3, L" ");
    }
    if (length > 6) {
        priceStr.insert(length - 6, L" ");
    }

    return priceStr + L" ₸";
}

// Вспомогательная функция для создания цвета
Windows::UI::Color CreateColor(uint8_t r, uint8_t g, uint8_t b) {
    Windows::UI::Color color;
    color.A = 255;
    color.R = r;
    color.G = g;
    color.B = b;
    return color;
}

namespace winrt::Kurs::implementation
{
    MainWindow::MainWindow()
    {
        InitializeComponent();
        InitializeCart();
    }

    int32_t MainWindow::MyProperty()
    {
        return 0;
    }

    void MainWindow::MyProperty(int32_t /* value */)
    {
    }

    void MainWindow::OnNavigationViewItemInvoked(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::Controls::NavigationViewItemInvokedEventArgs const& args)
    {
    }

    void MainWindow::InitializeCart()
    {
        // Добавляем тестовые товары в корзину с категориями
        shoppingCart.Add(Product(L"Смартфон Apple iPhone 17 Pro 12/256GB Deep Blue", 859990.0, 1, L"Электроника"));
        shoppingCart.Add(Product(L"Машинки Ideal Серия 2, масштаб 1/30-1/39", 7800.0, 3, L"Игрушки"));
        shoppingCart.Add(Product(L"Встраиваемая посудомоечная машина Gorenje GV520E11", 169990.0, 1, L"Бытовая техника"));

        UpdateCartDisplay();
    }

    void MainWindow::UpdateHeaderQuantity()
    {
        int totalItems = 0;
        for (int i = 0; i < shoppingCart.Count(); i++)
        {
            totalItems += shoppingCart[i].Quantity;
        }

        HeaderQuantityText().Text(std::to_wstring(totalItems));

        if (totalItems > 0) {
            HeaderQuantityBadge().Visibility(Visibility::Visible);
        }
        else {
            HeaderQuantityBadge().Visibility(Visibility::Collapsed);
        }
    }

    void MainWindow::CalculateDiscounts()
    {
        discountAmount = 0.0;

        for (int i = 0; i < activeDiscounts.Count(); i++)
        {
            auto& discount = activeDiscounts[i];

            switch (discount.Type)
            {
            case DiscountType::Percentage:
            {
                double total = 0.0;
                for (int j = 0; j < shoppingCart.Count(); j++)
                {
                    total += shoppingCart[j].GetTotalPrice();
                }
                discountAmount += total * (discount.Value / 100.0);
            }
            break;

            case DiscountType::FixedAmount:
                discountAmount += discount.Value;
                break;

            case DiscountType::BuyXGetY:
            {
                // Акция "3 по цене 2" - для игрушек
                if (discount.Category == L"Игрушки")
                {
                    for (int j = 0; j < shoppingCart.Count(); j++)
                    {
                        if (shoppingCart[j].Category == L"Игрушки")
                        {
                            int sets = shoppingCart[j].Quantity / 3; // Каждые 3 товара
                            discountAmount += sets * shoppingCart[j].Price; // Один товар бесплатно
                        }
                    }
                }
            }
            break;
            }
        }

        // Не позволяем скидке быть больше общей суммы
        double totalAmount = 0.0;
        for (int i = 0; i < shoppingCart.Count(); i++)
        {
            totalAmount += shoppingCart[i].GetTotalPrice();
        }

        if (discountAmount > totalAmount)
        {
            discountAmount = totalAmount;
        }
    }

    void MainWindow::UpdateCartDisplay()
    {
        // Очищаем панель товаров
        auto productsPanel = ProductsPanel();
        productsPanel.Children().Clear();

        // Добавляем товары из корзины
        for (int i = 0; i < shoppingCart.Count(); i++)
        {
            // Создаем контейнер для товара
            auto border = Border();
            border.BorderThickness(Thickness{ 1 });
            border.CornerRadius(CornerRadius{ 10 });
            border.Padding(Thickness{ 15 });
            border.Margin(Thickness{ 0, 0, 0, 10 });

            auto borderColor = CreateColor(229, 229, 229);
            border.BorderBrush(SolidColorBrush(borderColor));

            auto grid = Grid();

            // Создаем колонки
            ColumnDefinition col1, col2, col3;
            col1.Width(GridLengthHelper::FromPixels(120));
            col2.Width(GridLengthHelper::Auto());
            col3.Width(GridLengthHelper::FromPixels(200));
            grid.ColumnDefinitions().Append(col1);
            grid.ColumnDefinitions().Append(col2);
            grid.ColumnDefinitions().Append(col3);

            // Изображение товара
            Microsoft::UI::Xaml::Shapes::Rectangle image;
            image.Width(100);
            image.Height(100);

            auto fillColor = CreateColor(240, 240, 240);
            image.Fill(SolidColorBrush(fillColor));

            auto strokeColor = CreateColor(200, 200, 200);
            image.Stroke(SolidColorBrush(strokeColor));
            image.StrokeThickness(1);

            Grid::SetColumn(image, 0);

            // Информация о товаре
            StackPanel infoPanel;
            infoPanel.VerticalAlignment(VerticalAlignment::Center);
            infoPanel.Margin(Thickness{ 10, 0, 10, 0 });
            Grid::SetColumn(infoPanel, 1);

            // Название товара
            TextBlock nameText;
            nameText.Text(shoppingCart[i].Name);
            nameText.TextWrapping(TextWrapping::Wrap);
            nameText.FontSize(14);
            nameText.Margin(Thickness{ 0, 0, 0, 5 });

            // Категория товара
            TextBlock categoryText;
            categoryText.Text(shoppingCart[i].Category);
            categoryText.FontSize(12);
            categoryText.Foreground(SolidColorBrush(CreateColor(100, 100, 100)));
            categoryText.Margin(Thickness{ 0, 0, 0, 5 });

            // Проверяем есть ли скидки для этого товара
            bool hasDiscount = false;
            for (int j = 0; j < activeDiscounts.Count(); j++)
            {
                auto& discount = activeDiscounts[j];
                if (discount.Type == DiscountType::BuyXGetY && discount.Category == shoppingCart[i].Category)
                {
                    hasDiscount = true;
                    break;
                }
            }

            if (hasDiscount)
            {
                // Добавляем бейдж акции к товару
                TextBlock discountBadge;
                discountBadge.Text(L"🎁 Акция 3=2!");
                discountBadge.FontSize(10);
                discountBadge.Foreground(SolidColorBrush(CreateColor(255, 87, 34)));
                discountBadge.Margin(Thickness{ 0, 0, 0, 5 });
                infoPanel.Children().Append(discountBadge);
            }

            // Панель управления количеством
            StackPanel quantityPanel;
            quantityPanel.Orientation(Orientation::Horizontal);
            quantityPanel.VerticalAlignment(VerticalAlignment::Center);

            // Кнопка уменьшения
            Button decreaseButton;
            decreaseButton.Content(box_value(L"−"));
            decreaseButton.Width(30);
            decreaseButton.Height(30);
            auto whiteColor = CreateColor(255, 255, 255);
            decreaseButton.Background(SolidColorBrush(whiteColor));
            decreaseButton.BorderThickness(Thickness{ 1 });
            decreaseButton.BorderBrush(SolidColorBrush(strokeColor));
            decreaseButton.Tag(box_value(i));
            decreaseButton.Click({ this, &MainWindow::DecreaseQuantity_Click });

            // Отображение количества конкретного товара
            TextBlock itemQuantityText;
            itemQuantityText.Text(std::to_wstring(shoppingCart[i].Quantity) + L" шт.");
            itemQuantityText.FontSize(14);
            itemQuantityText.Margin(Thickness{ 10, 0, 10, 0 });
            itemQuantityText.VerticalAlignment(VerticalAlignment::Center);
            itemQuantityText.MinWidth(40);

            // Кнопка увеличения
            Button increaseButton;
            increaseButton.Content(box_value(L"+"));
            increaseButton.Width(30);
            increaseButton.Height(30);
            increaseButton.Background(SolidColorBrush(whiteColor));
            increaseButton.BorderThickness(Thickness{ 1 });
            increaseButton.BorderBrush(SolidColorBrush(strokeColor));
            increaseButton.Tag(box_value(i));
            increaseButton.Click({ this, &MainWindow::IncreaseQuantity_Click });

            // Цена товара
            TextBlock priceText;
            std::wstring priceStr = FormatPrice(shoppingCart[i].GetTotalPrice());
            priceText.Text(priceStr);
            priceText.FontSize(16);
            priceText.Margin(Thickness{ 15, 0, 0, 0 });
            priceText.VerticalAlignment(VerticalAlignment::Center);

            // Кнопка удаления
            Button removeButton;
            removeButton.Content(box_value(L"🗑️"));
            removeButton.Background(SolidColorBrush(whiteColor));
            removeButton.BorderThickness(Thickness{ 1 });
            removeButton.BorderBrush(SolidColorBrush(strokeColor));
            removeButton.Tag(box_value(i));
            removeButton.Click({ this, &MainWindow::RemoveProduct_Click });
            Grid::SetColumn(removeButton, 2);

            // Собираем все элементы
            quantityPanel.Children().Append(decreaseButton);
            quantityPanel.Children().Append(itemQuantityText);
            quantityPanel.Children().Append(increaseButton);
            quantityPanel.Children().Append(priceText);

            infoPanel.Children().Append(nameText);
            infoPanel.Children().Append(categoryText);
            infoPanel.Children().Append(quantityPanel);

            grid.Children().Append(image);
            grid.Children().Append(infoPanel);
            grid.Children().Append(removeButton);

            border.Child(grid);
            productsPanel.Children().Append(border);
        }

        UpdateSummary();
        UpdateHeaderQuantity();
    }

    void MainWindow::UpdateSummary()
    {
        int totalItems = 0;
        double totalAmount = 0.0;

        for (int i = 0; i < shoppingCart.Count(); i++)
        {
            totalItems += shoppingCart[i].Quantity;
            totalAmount += shoppingCart[i].GetTotalPrice();
        }

        TotalItemsText().Text(winrt::hstring(L"Товаров: " + std::to_wstring(totalItems) + L" шт."));

        // Рассчитываем скидки
        CalculateDiscounts();

        // Обновляем панель скидок
        auto discountsPanel = DiscountsPanel();
        discountsPanel.Children().Clear();

        if (activeDiscounts.Count() > 0)
        {
            // Заголовок скидок
            TextBlock discountsHeader;
            discountsHeader.Text(L"💎 Примененные скидки:");
            discountsHeader.FontSize(14);
            discountsHeader.Margin(Thickness{ 0, 0, 0, 8 });
            discountsPanel.Children().Append(discountsHeader);

            for (int i = 0; i < activeDiscounts.Count(); i++)
            {
                auto& discount = activeDiscounts[i];

                StackPanel discountRow;
                discountRow.Orientation(Orientation::Horizontal);
                discountRow.Margin(Thickness{ 0, 0, 0, 6 });

                // Иконка скидки
                TextBlock discountIcon;
                discountIcon.Text(L"✨");
                discountIcon.FontSize(12);
                discountIcon.Margin(Thickness{ 0, 0, 8, 0 });
                discountIcon.VerticalAlignment(VerticalAlignment::Center);

                TextBlock discountName;
                discountName.Text(discount.Description);
                discountName.FontSize(12);
                discountName.Width(120);
                discountName.VerticalAlignment(VerticalAlignment::Center);

                TextBlock discountValue;
                double discountSum = 0.0;

                switch (discount.Type)
                {
                case DiscountType::Percentage:
                {
                    double total = 0.0;
                    for (int j = 0; j < shoppingCart.Count(); j++)
                    {
                        total += shoppingCart[j].GetTotalPrice();
                    }
                    discountSum = total * (discount.Value / 100.0);
                }
                break;
                case DiscountType::FixedAmount:
                    discountSum = discount.Value;
                    break;
                case DiscountType::BuyXGetY:
                    // Расчет для акции "3 по цене 2"
                    if (discount.Category == L"Игрушки")
                    {
                        for (int j = 0; j < shoppingCart.Count(); j++)
                        {
                            if (shoppingCart[j].Category == L"Игрушки")
                            {
                                int sets = shoppingCart[j].Quantity / 3;
                                discountSum += sets * shoppingCart[j].Price;
                            }
                        }
                    }
                    break;
                }

                discountValue.Text(L"-" + FormatPrice(discountSum));
                discountValue.FontSize(12);
                discountValue.Foreground(SolidColorBrush(CreateColor(76, 175, 80)));
                discountValue.HorizontalAlignment(HorizontalAlignment::Right);
                discountValue.VerticalAlignment(VerticalAlignment::Center);

                discountRow.Children().Append(discountIcon);
                discountRow.Children().Append(discountName);
                discountRow.Children().Append(discountValue);

                discountsPanel.Children().Append(discountRow);
            }

            // Итоговая скидка
            StackPanel totalDiscountRow;
            totalDiscountRow.Orientation(Orientation::Horizontal);
            totalDiscountRow.Margin(Thickness{ 0, 8, 0, 0 });
            totalDiscountRow.Background(SolidColorBrush(CreateColor(240, 248, 255)));
            totalDiscountRow.Padding(Thickness{ 8, 6, 8, 6 });
            totalDiscountRow.CornerRadius(CornerRadius{ 4 });

            TextBlock totalDiscountText;
            totalDiscountText.Text(L"💰 Общая скидка:");
            totalDiscountText.FontSize(14);
            totalDiscountText.Width(120);
            totalDiscountText.VerticalAlignment(VerticalAlignment::Center);

            TextBlock totalDiscountValue;
            totalDiscountValue.Text(L"-" + FormatPrice(discountAmount));
            totalDiscountValue.FontSize(14);
            totalDiscountValue.Foreground(SolidColorBrush(CreateColor(76, 175, 80)));
            totalDiscountValue.HorizontalAlignment(HorizontalAlignment::Right);
            totalDiscountValue.VerticalAlignment(VerticalAlignment::Center);

            totalDiscountRow.Children().Append(totalDiscountText);
            totalDiscountRow.Children().Append(totalDiscountValue);

            discountsPanel.Children().Append(totalDiscountRow);
        }

        TotalAmountText().Text(FormatPrice(totalAmount));

        double finalAmount = totalAmount - discountAmount;
        if (finalAmount < 0) finalAmount = 0;

        FinalAmountText().Text(FormatPrice(finalAmount));

        // Подсветка выгоды
        if (discountAmount > 0)
        {
            auto finalAmountText = FinalAmountText();
            finalAmountText.Foreground(SolidColorBrush(CreateColor(76, 175, 80))); // Зеленый цвет при скидке
        }
        else
        {
            auto finalAmountText = FinalAmountText();
            finalAmountText.Foreground(SolidColorBrush(CreateColor(229, 57, 53))); // Красный цвет без скидки
        }
    }

    // Обработчики скидок
    void MainWindow::Apply10PercentDiscount_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        Discount discount;
        discount.Type = DiscountType::Percentage;
        discount.Value = 10.0;
        discount.Description = L"Скидка 10%";

        activeDiscounts.Add(discount);
        UpdateCartDisplay();
    }

    void MainWindow::Apply20PercentDiscount_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        Discount discount;
        discount.Type = DiscountType::Percentage;
        discount.Value = 20.0;
        discount.Description = L"Скидка 20%";

        activeDiscounts.Add(discount);
        UpdateCartDisplay();
    }

    void MainWindow::ApplyFixedDiscount_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        Discount discount;
        discount.Type = DiscountType::FixedAmount;
        discount.Value = 5000.0;
        discount.Description = L"Скидка 5000₸";

        activeDiscounts.Add(discount);
        UpdateCartDisplay();
    }

    void MainWindow::ApplyBuy2Get1Discount_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        Discount discount;
        discount.Type = DiscountType::BuyXGetY;
        discount.Value = 3.0; // 3 по цене 2
        discount.Description = L"3=2 (игрушки)";
        discount.Category = L"Игрушки";

        activeDiscounts.Add(discount);
        UpdateCartDisplay();
    }

    void MainWindow::ClearDiscounts_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        activeDiscounts.Clear();
        discountAmount = 0.0;
        UpdateCartDisplay();
    }

    void MainWindow::IncreaseQuantity_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        auto button = sender.as<Button>();
        if (button)
        {
            int index = unbox_value<int>(button.Tag());
            if (index >= 0 && index < shoppingCart.Count())
            {
                shoppingCart[index].IncreaseQuantity(1);
                UpdateCartDisplay();
            }
        }
    }

    void MainWindow::DecreaseQuantity_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        auto button = sender.as<Button>();
        if (button)
        {
            int index = unbox_value<int>(button.Tag());
            if (index >= 0 && index < shoppingCart.Count())
            {
                if (shoppingCart[index].Quantity > 1)
                {
                    shoppingCart[index].DecreaseQuantity(1);
                    UpdateCartDisplay();
                }
            }
        }
    }

    void MainWindow::RemoveProduct_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        auto button = sender.as<Button>();
        if (button)
        {
            int index = unbox_value<int>(button.Tag());
            if (index >= 0 && index < shoppingCart.Count())
            {
                shoppingCart.RemoveAt(index);
                UpdateCartDisplay();
            }
        }
    }

    void MainWindow::ConfirmOrder_Click(winrt::Windows::Foundation::IInspectable const& sender,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
    {
        if (shoppingCart.Count() == 0)
        {
            auto dialog = ContentDialog();
            dialog.Title(box_value(L"Корзина пуста"));
            dialog.Content(box_value(L"Добавьте товары в корзину перед оформлением заказа."));
            dialog.CloseButtonText(L"OK");
            dialog.XamlRoot(this->Content().XamlRoot());
            dialog.ShowAsync();
            return;
        }

        double totalAmount = 0.0;
        for (int i = 0; i < shoppingCart.Count(); i++)
        {
            totalAmount += shoppingCart[i].GetTotalPrice();
        }

        CalculateDiscounts();
        double finalAmount = totalAmount - discountAmount;
        if (finalAmount < 0) finalAmount = 0;

        std::wstring message = L"Ваш заказ на сумму " + FormatPrice(finalAmount);
        if (discountAmount > 0)
        {
            message += L" (скидка: " + FormatPrice(discountAmount) + L")";
        }
        message += L" успешно оформлен.";

        auto dialog = ContentDialog();
        dialog.Title(box_value(L"Заказ подтвержден!"));
        dialog.Content(box_value(message));
        dialog.CloseButtonText(L"OK");
        dialog.XamlRoot(this->Content().XamlRoot());
        dialog.ShowAsync();

        shoppingCart.Clear();
        activeDiscounts.Clear();
        discountAmount = 0.0;
        UpdateCartDisplay();
    }
}