#pragma once

// Контракт классов-атрибутов:
// Health - изменяемый атрибут: значение меняется только через decrease/increase
// с проверками (от нуля до начального значения)
// Armor и Attack - неизменяемые после создания: модификаторов нет,
// копирование разрешено осознанно, юнит копирует атрибуты в свои поля
class Health {
public:
    explicit Health(int value);
    int getValue() const;
    int getMaxValue() const;
    void decrease(int amount);
    void increase(int amount);
    bool isZero() const;
private:
    int value;
    int maxValue;
};

class Armor {
public:
    explicit Armor(int value);
    Armor& operator=(const Armor&) = delete;
    int getValue() const;
    int reduceDamage(int damage) const;
private:
    int value;
};

class Attack {
public:
    explicit Attack(int value);
    Attack& operator=(const Attack&) = delete;
    int getValue() const;
    int calculateDamage(const Armor& targetArmor) const;
private:
    int value;
};