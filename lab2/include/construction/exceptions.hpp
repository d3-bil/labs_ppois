#pragma once
#include <stdexcept>
#include <string>

namespace construction {

/// Базовое исключение всей предметной области.
class ConstructionException : public std::runtime_error {
public:
    explicit ConstructionException(const std::string& msg) : std::runtime_error(msg) {}
};

/// Недостаточно денег на счёте.
class InsufficientFundsException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Некорректные данные сотрудника или контакта.
class InvalidWorkerDataException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Проект не найден.
class ProjectNotFoundException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Некорректные данные проекта, сметы или чертежа.
class InvalidProjectDataException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Материала на складе не хватает.
class MaterialShortageException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Некорректные данные материала или заказа.
class InvalidMaterialDataException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Техника занята или сломана.
class EquipmentNotAvailableException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Рабочий занят или не подходит.
class WorkerNotAvailableException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Разрешение на строительство недействительно.
class InvalidPermitException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Нарушена техника безопасности.
class SafetyViolationException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Превышен бюджет.
class BudgetExceededException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

/// Срок сдачи сорван.
class DeadlineMissedException : public ConstructionException {
public:
    using ConstructionException::ConstructionException;
};

}  // namespace construction
