#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <cmath>

int GetYearsDifference(const std::tm& start, const std::tm& end) {
    int years = end.tm_year - start.tm_year;
    if (end.tm_mon < start.tm_mon || (end.tm_mon == start.tm_mon && end.tm_mday < start.tm_mday)) {
        years--;
    }
    return years > 0 ? years : 0;
}

class Employee {
protected:
    std::string name;
    int id;
    double taxRate;
    std::tm hireDate;

public:
    Employee(const std::string& name, int id, double taxRate, const std::tm& hireDate)
        : name(name), id(id), taxRate(taxRate), hireDate(hireDate) {}

    virtual ~Employee() {}

    virtual double GetGrossSalary() const = 0;

    virtual double CalculateNetSalary() const {
        double gross = GetGrossSalary();
        double tax = gross * taxRate;
        return gross - tax;
    }

    virtual double CalculateLoyaltyBonus() const {
        std::time_t t = std::time(nullptr);
        std::tm now;
        localtime_s(&now, &t);

        int yearsWorked = GetYearsDifference(hireDate, now);
        double bonusPercent = std::min(yearsWorked * 2.0, 20.0) / 100.0;
        return GetGrossSalary() * bonusPercent;
    }

    double CalculateTotalPay() const {
        return CalculateNetSalary() + CalculateLoyaltyBonus();
    }

    friend std::ostream& operator<<(std::ostream& os, const Employee& emp);

    virtual void Print(std::ostream& os) const {
        char dateBuffer[11];
        std::strftime(dateBuffer, sizeof(dateBuffer), "%d.%m.%Y", &hireDate);
        
        os << "ID: " << id 
           << " | Name: " << name 
           << " | Hire Date: " << dateBuffer
           << " | Tax: " << std::fixed << std::setprecision(0) << (taxRate * 100) << "%";
    }

    const std::string& GetName() const { return name; }
    int GetId() const { return id; }
};

std::ostream& operator<<(std::ostream& os, const Employee& emp) {
    emp.Print(os);
    return os;
}

class SalariedEmployee : public Employee {
private:
    double monthlySalary;

public:
    SalariedEmployee(const std::string& name, int id, double taxRate, const std::tm& hireDate, double monthlySalary)
        : Employee(name, id, taxRate, hireDate), monthlySalary(monthlySalary) {}

    double GetGrossSalary() const override {
        return monthlySalary;
    }

    void IncreaseMonthlySalary(double amount) {
        if (amount > 0) {
            monthlySalary += amount;
        }
    }

    void Print(std::ostream& os) const override {
        Employee::Print(os);
        os << " | Type: Salaried"
           << " | Gross Salary: " << std::fixed << std::setprecision(2) << monthlySalary
           << " | Total Pay: " << CalculateTotalPay();
    }
};

class CommissionEmployee : public Employee {
private:
    double baseSalary;
    double salesAmount;
    double commissionRate;

public:
    CommissionEmployee(const std::string& name, int id, double taxRate, const std::tm& hireDate, 
                       double baseSalary, double commissionRate)
        : Employee(name, id, taxRate, hireDate), baseSalary(baseSalary), salesAmount(0.0), commissionRate(commissionRate) {}

    double GetGrossSalary() const override {
        return baseSalary + (salesAmount * commissionRate);
    }

    void SetMonthlySales(double sales) {
        salesAmount = sales;
    }

    void IncreaseCommissionRate(double additionalPercent) {
        if (additionalPercent > 0) {
            commissionRate += additionalPercent;
        }
    }

    void Print(std::ostream& os) const override {
        Employee::Print(os);
        os << " | Type: Commission"
           << " | Base: " << std::fixed << std::setprecision(2) << baseSalary
           << " | Rate: " << std::setprecision(1) << (commissionRate * 100) << "%"
           << " | Sales: " << salesAmount
           << " | Total Pay: " << CalculateTotalPay();
    }
};

int main() {

    std::tm hireDate1 = {};
    hireDate1.tm_year = 2020 - 1900;
    hireDate1.tm_mon = 2;
    hireDate1.tm_mday = 15;

    std::tm hireDate2 = {};
    hireDate2.tm_year = 2023 - 1900;
    hireDate2.tm_mon = 0;
    hireDate2.tm_mday = 10;

    std::tm hireDate3 = {};
    hireDate3.tm_year = 2018 - 1900;
    hireDate3.tm_mon = 4;
    hireDate3.tm_mday = 1;

    SalariedEmployee empSal("Ivan Ivanov", 101, 0.13, hireDate1, 80000.0);
    CommissionEmployee empCom("Petr Petrov", 102, 0.13, hireDate2, 30000.0, 0.05);
    SalariedEmployee empVeteran("Semen Semenov", 103, 0.13, hireDate3, 70000.0);

    std::cout << "=== CURRENT STATE ===" << std::endl;
    std::cout << empSal << std::endl;
    std::cout << empCom << std::endl;
    std::cout << empVeteran << std::endl;

    std::cout << "\n=== SALARY INCREASE HIERARCHY DEMO ===" << std::endl;
    
    std::cout << "\n[Option 1] Monthly salary increase by 10000:" << std::endl;
    empSal.IncreaseMonthlySalary(10000.0);
    std::cout << empSal << std::endl;

    std::cout << "\n[Option 2] Commission rate increase by 2%:" << std::endl;
    empCom.SetMonthlySales(200000.0);
    empCom.IncreaseCommissionRate(0.02);
    std::cout << empCom << std::endl;

    std::cout << "\n[Option 3] Promotion to Senior Manager (fixed salary):" << std::endl;
    SalariedEmployee empPromoted(empCom.GetName(), empCom.GetId(), 0.13, hireDate2, 60000.0);
    std::cout << empPromoted << std::endl;

    std::cout << "\n[Option 4] Loyalty bonus effect (since 2018):" << std::endl;
    std::cout << "Employee: " << empVeteran.GetName() << std::endl;
    std::cout << "Gross: " << empVeteran.GetGrossSalary() << std::endl;
    std::cout << "Net (after tax): " << empVeteran.CalculateNetSalary() << std::endl;
    std::cout << "Loyalty bonus: " << empVeteran.CalculateLoyaltyBonus() << std::endl;
    std::cout << "TOTAL PAY: " << empVeteran.CalculateTotalPay() << std::endl;

    return 0;
}