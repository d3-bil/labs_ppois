# Лабораторная работа №2. Строительная компания (ООП, C++17)

Модель строительной компании: люди, материалы, техника, проекты, деньги, безопасность.
Доменная модель (`include/construction`) не зависит от консоли; консольное меню лежит отдельно в `src/cli`.

## Структура

| Путь | Назначение |
|---|---|
| `include/construction/` | Доменные классы и исключения (заголовочные файлы) |
| `src/cli/`, `src/main.cpp` | Консольный интерфейс (меню) |
| `tests/` | Unit-тесты (собственный мини-фреймворк, запускаются из консоли) |
| `scripts/` | Покрытие, проверка стиля, генератор этого README |

## Команды (всё из консоли, IDE не нужна)

Нужны `g++` (C++17), `make`, `python3`; для линтера ещё `cppcheck`.

| Команда | Что делает |
|---|---|
| `make build` | Собирает CLI в `build/construction_cli` |
| `make test` | Собирает и запускает unit-тесты |
| `make coverage` | Тесты + покрытие строк, падает при покрытии < 90% |
| `make lint` | Проверка стиля (`scripts/check_style.py`) и `cppcheck` |
| `make readme` | Пересоздаёт этот README |
| `make clean` | Удаляет `build/` |

Запуск программы: `./build/construction_cli` (меню с номерами пунктов).


## Итоговая статистика

| Показатель | Требование | Факт |
|---|---|---|
| Классы | ≥ 50 | 52 |
| Поля | ≥ 150 | 202 |
| Поведения (методы) | ≥ 100 | 155 |
| Ассоциации | ≥ 30 | 63 |
| Исключения | ≥ 12 | 13 |

## Сводная таблица

Формат: Класс | число полей | число методов | связанные классы.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Accountant | 2 | 3 | BankAccount, Contract, Salary, TaxCalculator |
| Address | 4 | 3 | — |
| Architect | 2 | 3 | Blueprint |
| BankAccount | 3 | 3 | — |
| Blueprint | 5 | 3 | — |
| Budget | 3 | 3 | Project |
| Building | 5 | 3 | Blueprint, Stage |
| Client | 3 | 3 | — |
| ConcreteMixer | 2 | 2 | — |
| ConstructionCompany | 6 | 5 | Accountant, BankAccount, HRManager, Payment, Project, Warehouse, Worker |
| ContactInfo | 3 | 3 | Address |
| Contract | 5 | 3 | Client, Project |
| Crane | 2 | 2 | — |
| Employee | 5 | 4 | — |
| Engineer | 3 | 3 | Blueprint |
| Equipment | 5 | 3 | — |
| EquipmentRental | 4 | 3 | Equipment |
| Estimate | 4 | 3 | Material |
| Excavator | 2 | 2 | — |
| ExpenseTracker | 3 | 4 | — |
| Foreman | 3 | 3 | Worker |
| HRManager | 2 | 3 | Employee |
| IncidentReport | 6 | 3 | Site, Worker |
| Inspection | 4 | 2 | Project, SafetyInspector |
| Insurance | 5 | 3 | Project |
| Invoice | 5 | 3 | Contract |
| MaintenanceRecord | 4 | 2 | Equipment |
| Material | 4 | 3 | — |
| MaterialDelivery | 4 | 2 | PurchaseOrder, Warehouse |
| Notification | 4 | 2 | Person |
| Payment | 4 | 2 | BankAccount, Invoice |
| Permit | 5 | 3 | — |
| Person | 4 | 3 | ContactInfo |
| Project | 9 | 5 | Building, Client, Permit, Site |
| PurchaseOrder | 5 | 4 | Material, Supplier |
| Qualification | 4 | 3 | — |
| QualityCheck | 4 | 2 | Building |
| SafetyInspector | 2 | 2 | Site |
| SafetyTraining | 4 | 2 | Worker |
| Salary | 4 | 3 | Employee |
| Site | 4 | 3 | Address, Equipment, Foreman |
| Stage | 3 | 3 | Task |
| StockItem | 3 | 3 | Material |
| Subcontractor | 5 | 3 | ContactInfo |
| Supplier | 4 | 3 | ContactInfo, Material |
| Task | 5 | 3 | Worker |
| TaxCalculator | 4 | 3 | — |
| Timesheet | 3 | 3 | Worker |
| Warehouse | 3 | 4 | Address, Material, StockItem |
| Warranty | 4 | 3 | Project |
| WorkSchedule | 3 | 3 | Foreman, Worker |
| Worker | 4 | 5 | Qualification |

## Исключения

1. `ConstructionException` (наследует `std::runtime_error`): Базовое исключение всей предметной области.
2. `InsufficientFundsException` (наследует `ConstructionException`): Недостаточно денег на счёте.
3. `InvalidWorkerDataException` (наследует `ConstructionException`): Некорректные данные сотрудника или контакта.
4. `ProjectNotFoundException` (наследует `ConstructionException`): Проект не найден.
5. `InvalidProjectDataException` (наследует `ConstructionException`): Некорректные данные проекта, сметы или чертежа.
6. `MaterialShortageException` (наследует `ConstructionException`): Материала на складе не хватает.
7. `InvalidMaterialDataException` (наследует `ConstructionException`): Некорректные данные материала или заказа.
8. `EquipmentNotAvailableException` (наследует `ConstructionException`): Техника занята или сломана.
9. `WorkerNotAvailableException` (наследует `ConstructionException`): Рабочий занят или не подходит.
10. `InvalidPermitException` (наследует `ConstructionException`): Разрешение на строительство недействительно.
11. `SafetyViolationException` (наследует `ConstructionException`): Нарушена техника безопасности.
12. `BudgetExceededException` (наследует `ConstructionException`): Превышен бюджет.
13. `DeadlineMissedException` (наследует `ConstructionException`): Срок сдачи сорван.

## Подробное описание классов

### Accountant  (`finance.hpp`)
- **Наследует:** Employee
- **Поля:** accounts, tax
- **Методы:** pay_salary(), issue_invoice(), total_balance()
- **Ассоциации:** BankAccount, Contract, Salary, TaxCalculator

### Address  (`people.hpp`)
- **Поля:** street, city, postal_code, country
- **Методы:** full(), is_in_city(), same_as()
- **Ассоциации:** —

### Architect  (`projects.hpp`)
- **Наследует:** Employee
- **Поля:** style, blueprints
- **Методы:** create_blueprint(), revise_blueprint(), count_approved()
- **Ассоциации:** Blueprint

### BankAccount  (`finance.hpp`)
- **Поля:** number, owner, balance
- **Методы:** deposit(), withdraw(), transfer()
- **Ассоциации:** —

### Blueprint  (`projects.hpp`)
- **Поля:** title, area, floors, version, approved
- **Методы:** approve(), revise(), volume()
- **Ассоциации:** —

### Budget  (`finance.hpp`)
- **Поля:** project, planned, allocated
- **Методы:** allocate(), remaining(), is_exceeded()
- **Ассоциации:** Project

### Building  (`projects.hpp`)
- **Поля:** name, floors, area, blueprint, stages
- **Методы:** add_stage(), total_progress(), is_finished()
- **Ассоциации:** Blueprint, Stage

### Client  (`people.hpp`)
- **Наследует:** Person
- **Поля:** client_id, balance, projects_count
- **Методы:** deposit(), pay(), is_vip()
- **Ассоциации:** —

### ConcreteMixer  (`equipment.hpp`)
- **Наследует:** Equipment
- **Поля:** capacity, batches_done
- **Методы:** batches_needed(), mix()
- **Ассоциации:** —

### ConstructionCompany  (`company.hpp`)
- **Поля:** name, hr, accountant, warehouse, account, projects
- **Методы:** add_project(), find_project(), hire_worker(), receive_payment(), total_budget()
- **Ассоциации:** Accountant, BankAccount, HRManager, Payment, Project, Warehouse, Worker

### ContactInfo  (`people.hpp`)
- **Поля:** phone, email, address
- **Методы:** is_valid_email(), update_phone(), move()
- **Ассоциации:** Address

### Contract  (`finance.hpp`)
- **Поля:** number, client, project, amount, signed_day
- **Методы:** sign(), is_signed(), penalty()
- **Ассоциации:** Client, Project

### Crane  (`equipment.hpp`)
- **Наследует:** Equipment
- **Поля:** max_load, height_m
- **Методы:** can_lift(), lift()
- **Ассоциации:** —

### Employee  (`people.hpp`)
- **Наследует:** Person
- **Поля:** employee_id, position, base_salary, hired_year, active
- **Методы:** validate(), years_of_service(), raise_salary(), dismiss()
- **Ассоциации:** —

### Engineer  (`projects.hpp`)
- **Наследует:** Employee
- **Поля:** specialization, license_number, max_floors
- **Методы:** approve_blueprint(), calc_load(), estimate_concrete()
- **Ассоциации:** Blueprint

### Equipment  (`equipment.hpp`)
- **Поля:** name, serial, daily_cost, available, hours_used
- **Методы:** reserve(), return_back(), wear()
- **Ассоциации:** —

### EquipmentRental  (`equipment.hpp`)
- **Поля:** equipment, days, started_day, penalty_rate
- **Методы:** total_cost(), is_overdue(), penalty()
- **Ассоциации:** Equipment

### Estimate  (`projects.hpp`)
- **Поля:** labor_cost, contingency, currency, items
- **Методы:** add_item(), total(), with_contingency()
- **Ассоциации:** Material

### Excavator  (`equipment.hpp`)
- **Наследует:** Equipment
- **Поля:** bucket_volume, fuel_per_hour
- **Методы:** dig_volume(), fuel_needed()
- **Ассоциации:** —

### ExpenseTracker  (`finance.hpp`)
- **Поля:** limit, expenses, categories
- **Методы:** add_expense(), total(), by_category(), is_over_limit()
- **Ассоциации:** —

### Foreman  (`people.hpp`)
- **Наследует:** Employee
- **Поля:** team, bonus_rate, site_name
- **Методы:** add_worker(), remove_worker(), team_payroll()
- **Ассоциации:** Worker

### HRManager  (`people.hpp`)
- **Наследует:** Employee
- **Поля:** employees, vacancies
- **Методы:** hire(), fire(), average_salary()
- **Ассоциации:** Employee

### IncidentReport  (`safety.hpp`)
- **Поля:** number, site, description, severity, day, injured
- **Методы:** is_serious(), escalate(), has_victim()
- **Ассоциации:** Site, Worker

### Inspection  (`safety.hpp`)
- **Поля:** project, inspector, day, passed
- **Методы:** conduct(), fail()
- **Ассоциации:** Project, SafetyInspector

### Insurance  (`safety.hpp`)
- **Поля:** policy_number, coverage, premium, valid_until, project
- **Методы:** is_active(), claim(), renew()
- **Ассоциации:** Project

### Invoice  (`finance.hpp`)
- **Поля:** number, contract, amount, due_day, paid
- **Методы:** is_overdue(), mark_paid(), with_penalty()
- **Ассоциации:** Contract

### MaintenanceRecord  (`equipment.hpp`)
- **Поля:** equipment, mechanic_name, day, cost
- **Методы:** perform(), is_expensive()
- **Ассоциации:** Equipment

### Material  (`materials.hpp`)
- **Поля:** name, unit, price_per_unit, weight_per_unit
- **Методы:** cost_for(), total_weight(), apply_discount()
- **Ассоциации:** —

### MaterialDelivery  (`materials.hpp`)
- **Поля:** order, warehouse, delivered_qty, day
- **Методы:** is_complete(), unload()
- **Ассоциации:** PurchaseOrder, Warehouse

### Notification  (`company.hpp`)
- **Поля:** recipient, text, day, read
- **Методы:** send(), mark_read()
- **Ассоциации:** Person

### Payment  (`finance.hpp`)
- **Поля:** invoice, payer_account, receiver_account, amount
- **Методы:** execute(), refund()
- **Ассоциации:** BankAccount, Invoice

### Permit  (`projects.hpp`)
- **Поля:** number, issued_day, valid_days, authority, revoked
- **Методы:** is_valid(), revoke(), extend()
- **Ассоциации:** —

### Person  (`people.hpp`)
- **Поля:** first_name, last_name, birth_year, contact
- **Методы:** full_name(), age(), is_adult()
- **Ассоциации:** ContactInfo

### Project  (`projects.hpp`)
- **Поля:** name, client, site, permit, budget, deadline_day, spent, started_day, buildings
- **Методы:** start(), spend(), add_building(), is_finished(), check_deadline()
- **Ассоциации:** Building, Client, Permit, Site

### PurchaseOrder  (`materials.hpp`)
- **Поля:** order_id, supplier, material, quantity, delivered
- **Методы:** validate(), total_price(), mark_delivered(), is_valid()
- **Ассоциации:** Material, Supplier

### Qualification  (`people.hpp`)
- **Поля:** name, level, issued_year, valid_years
- **Методы:** is_valid(), expires_in(), upgrade()
- **Ассоциации:** —

### QualityCheck  (`safety.hpp`)
- **Поля:** building, score, threshold, day
- **Методы:** is_acceptable(), evaluate()
- **Ассоциации:** Building

### SafetyInspector  (`safety.hpp`)
- **Наследует:** Employee
- **Поля:** certificate, inspections_done
- **Методы:** inspect(), issue_report()
- **Ассоциации:** Site

### SafetyTraining  (`safety.hpp`)
- **Поля:** topic, day, duration_hours, participants
- **Методы:** is_attended(), enroll()
- **Ассоциации:** Worker

### Salary  (`finance.hpp`)
- **Поля:** employee, hours, bonus, tax_rate
- **Методы:** gross(), net(), apply_bonus()
- **Ассоциации:** Employee

### Site  (`projects.hpp`)
- **Поля:** address, area, foreman, equipment
- **Методы:** add_equipment(), remove_equipment(), is_staffed()
- **Ассоциации:** Address, Equipment, Foreman

### Stage  (`projects.hpp`)
- **Поля:** name, order, tasks
- **Методы:** add_task(), progress(), is_done()
- **Ассоциации:** Task

### StockItem  (`materials.hpp`)
- **Поля:** material, quantity, min_level
- **Методы:** add(), remove(), is_low()
- **Ассоциации:** Material

### Subcontractor  (`people.hpp`)
- **Поля:** name, speciality, rate_per_day, contact, booked_days
- **Методы:** cost_for(), book(), free_days()
- **Ассоциации:** ContactInfo

### Supplier  (`materials.hpp`)
- **Поля:** name, contact, rating, catalog
- **Методы:** offers(), add_to_catalog(), rate()
- **Ассоциации:** ContactInfo, Material

### Task  (`projects.hpp`)
- **Поля:** name, duration_days, assigned, progress, done
- **Методы:** assign_worker(), advance(), finish()
- **Ассоциации:** Worker

### TaxCalculator  (`finance.hpp`)
- **Поля:** year, vat_rate, income_tax_rate, social_rate
- **Методы:** vat(), income_tax(), total_tax()
- **Ассоциации:** —

### Timesheet  (`company.hpp`)
- **Поля:** worker, norm_hours, hours
- **Методы:** log(), total_hours(), overtime()
- **Ассоциации:** Worker

### Warehouse  (`materials.hpp`)
- **Поля:** address, capacity, items
- **Методы:** find(), used_capacity(), receive(), issue()
- **Ассоциации:** Address, Material, StockItem

### Warranty  (`safety.hpp`)
- **Поля:** project, years, start_day, covered_items
- **Методы:** is_valid(), extend(), covers()
- **Ассоциации:** Project

### WorkSchedule  (`company.hpp`)
- **Поля:** foreman, hours_per_day, shifts
- **Методы:** add_shift(), workers_on(), total_hours()
- **Ассоциации:** Foreman, Worker

### Worker  (`people.hpp`)
- **Наследует:** Employee
- **Поля:** trade, hourly_rate, busy, qualifications
- **Методы:** check_rate(), assign(), release(), calc_pay(), has_qualification()
- **Ассоциации:** Qualification
