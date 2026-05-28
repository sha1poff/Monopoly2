#include "Field.h"
#include "Cell.h"
#include "Property.h"


Field::Field() {
    // Индекс 0
    cells.push_back(std::make_unique<Cell>("Вперед", CellType::Start));
    // Индекс 1 (Коричневая)
    cells.push_back(std::make_unique<Street>("Житная ул.", StreetColor::BROWN, 60, 2));
    // Индекс 2
    cells.push_back(std::make_unique<Cell>("Общественная казна", CellType::Chest));
    // Индекс 3 (Коричневая)
    cells.push_back(std::make_unique<Street>("Нагатинская ул.", StreetColor::BROWN, 60, 4));
    // Индекс 4
    cells.push_back(std::make_unique<TaxCell>("Подоходный налог", 200));
    // Индекс 5 (Вокзал)
    cells.push_back(std::make_unique<Railroad>("Курский вокзал"));
    // Индекс 6 (Бирюзовая)
    cells.push_back(std::make_unique<Street>("Варшавское шоссе", StreetColor::LIGHTBLUE, 100, 6));
    // Индекс 7
    cells.push_back(std::make_unique<Cell>("Шанс", CellType::Chance));
    // Индекс 8 (Бирюзовая)
    cells.push_back(std::make_unique<Street>("Газетный переулок", StreetColor::LIGHTBLUE, 100, 6));
    // Индекс 9 (Бирюзовая)
    cells.push_back(std::make_unique<Street>("Первая Парковая ул.", StreetColor::LIGHTBLUE, 120, 8));
    // Индекс 10
    cells.push_back(std::make_unique<JailCell>());
    // Индекс 11 (Розовая)
    cells.push_back(std::make_unique<Street>("ул. Полянка", StreetColor::PINK, 140, 10));
    // Индекс 12 (Коммунальное предприятие)
    cells.push_back(std::make_unique<Utility>("Электросеть"));
    // Индекс 13 (Розовая)
    cells.push_back(std::make_unique<Street>("ул. Сретенка", StreetColor::PINK, 140, 10));
    // Индекс 14 (Розовая)
    cells.push_back(std::make_unique<Street>("Ростовская наб.", StreetColor::PINK, 160, 12));
    // Индекс 15 (Вокзал)
    cells.push_back(std::make_unique<Railroad>("Казанский вокзал"));
    // Индекс 16 (Оранжевая)
    cells.push_back(std::make_unique<Street>("Рязанский проспект", StreetColor::ORANGE, 180, 14));
    // Индекс 17
    cells.push_back(std::make_unique<Cell>("Общественная казна", CellType::Chest));
    // Индекс 18 (Оранжевая)
    cells.push_back(std::make_unique<Street>("ул. Вавилова", StreetColor::ORANGE, 180, 14));
    // Индекс 19 (Оранжевая)
    cells.push_back(std::make_unique<Street>("Рублёвское шоссе", StreetColor::ORANGE, 200, 16));
    // Индекс 20
    cells.push_back(std::make_unique<FreeParkingCell>());
    // Индекс 21 (Красная)
    cells.push_back(std::make_unique<Street>("Тверская ул.", StreetColor::RED, 220, 18));
    // Индекс 22
    cells.push_back(std::make_unique<Cell>("Шанс", CellType::Chance));
    // Индекс 23 (Красная)
    cells.push_back(std::make_unique<Street>("ул. Большая Дмитровка", StreetColor::RED, 220, 18));
    // Индекс 24 (Красная)
    cells.push_back(std::make_unique<Street>("Триумфальная площадь", StreetColor::RED, 240, 20));
    // Индекс 25 (Вокзал)
    cells.push_back(std::make_unique<Railroad>("Ленинградский вокзал"));
    // Индекс 26 (Желтая)
    cells.push_back(std::make_unique<Street>("Грузинский вал", StreetColor::YELLOW, 260, 22));
    // Индекс 27 (Желтая)
    cells.push_back(std::make_unique<Street>("Новинский бульвар", StreetColor::YELLOW, 260, 22));
    // Индекс 28 (Коммунальное предприятие)
    cells.push_back(std::make_unique<Utility>("Водопровод"));
    // Индекс 29 (Желтая)
    cells.push_back(std::make_unique<Street>("Смоленская площадь", StreetColor::YELLOW, 280, 24));
    // Индекс 30
    cells.push_back(std::make_unique<GoToJailCell>());
    // Индекс 31 (Зеленая)
    cells.push_back(std::make_unique<Street>("Гранатный переулок", StreetColor::GREEN, 300, 26));
    // Индекс 32 (Зеленая)
    cells.push_back(std::make_unique<Street>("Гоголевский бульвар", StreetColor::GREEN, 300, 26));
    // Индекс 33
    cells.push_back(std::make_unique<Cell>("Общественная казна", CellType::Chest));
    // Индекс 34 (Зеленая)
    cells.push_back(std::make_unique<Street>("Кутузовский проспект", StreetColor::GREEN, 320, 28));
    // Индекс 35 (Вокзал)
    cells.push_back(std::make_unique<Railroad>("Рижский вокзал"));
    // Индекс 36
    cells.push_back(std::make_unique<Cell>("Шанс", CellType::Chance));
    // Индекс 37 (Синяя)
    cells.push_back(std::make_unique<Street>("Малая Бронная", StreetColor::DARKBLUE, 350, 35));
    // Индекс 38
    cells.push_back(std::make_unique<TaxCell>("Налог на сверхприбыль", 100));
    // Индекс 39 (Синяя)
    cells.push_back(std::make_unique<Street>("ул. Арбат", StreetColor::DARKBLUE, 400, 50));
}

Cell* Field::GetCell(int index) {
    return cells[index].get();
}