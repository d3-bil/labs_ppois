# Laboratory Work №2. Large-Scale OOP Project
**Variant:** Construction Company

Row format: `Class | number of fields | number of methods | related classes`.

| Class | Fields | Methods | Associations (Related classes) |
|---|---|---|---|
| Accountant | 2 | 3 | BankAccount, Contract, Invoice, Salary, TaxCalculator |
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
| SafetyInspector | 2 | 2 | IncidentReport, Site |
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

### Exceptions (13)

- ConstructionException
- InsufficientFundsException
- InvalidWorkerDataException
- ProjectNotFoundException
- InvalidProjectDataException
- MaterialShortageException
- InvalidMaterialDataException
- EquipmentNotAvailableException
- WorkerNotAvailableException
- InvalidPermitException
- SafetyViolationException
- BudgetExceededException
- DeadlineMissedException

### Final Statistics

| Indicator | Value |
|---|---|
| Fields | 202 |
| Behaviors | 155 |
| Associations | 65 |
| Exceptions | 13 |
