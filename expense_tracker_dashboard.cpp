#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <map>
#include <algorithm>

struct Transaction {
    std::string date;     
    std::string category; 
    std::string note;
    double amount;
};

class ExpenseDashboard {
private:
    std::vector<Transaction> records;
    double monthlyBudget = 25000.0; 
    const std::string filename = "expenses.csv";

    void saveToFile() {
        std::ofstream file(filename);
        file << monthlyBudget << "\n";
        for (const auto& t : records) {
            file << t.date << "," << t.category << "," << t.note << "," << t.amount << "\n";
        }
    }

    void loadFromFile() {
        std::ifstream file(filename);
        if (!file.is_open()) return;

        std::string line;
        if (std::getline(file, line)) {
            try { monthlyBudget = std::stod(line); } catch (...) {}
        }

        while (std::getline(file, line)) {
            std::stringstream ss(line);
            Transaction t;
            std::string amtStr;
            if (std::getline(ss, t.date, ',') &&
                std::getline(ss, t.category, ',') &&
                std::getline(ss, t.note, ',') &&
                std::getline(ss, amtStr, ',')) {
                t.amount = std::stod(amtStr);
                records.push_back(t);
            }
        }
    }

public:
    ExpenseDashboard() { loadFromFile(); }

    void setBudget(double b) {
        monthlyBudget = b;
        saveToFile();
    }

    void addExpense(const std::string& date, const std::string& cat, const std::string& note, double amt) {
        records.push_back({date, cat, note, amt});
        saveToFile();
    }

    void deleteExpense(size_t index) {
        if (index < records.size()) {
            records.erase(records.begin() + index);
            saveToFile();
        }
    }

    void renderDashboard() const {
        double totalSpent = 0.0;
        std::map<std::string, double> categoryTotals;

        for (const auto& t : records) {
            totalSpent += t.amount;
            categoryTotals[t.category] += t.amount;
        }

        double remaining = monthlyBudget - totalSpent;
        double percentUsed = (monthlyBudget > 0) ? (totalSpent / monthlyBudget) * 100.0 : 0.0;

        std::cout << "\n============================================================\n";
        std::cout << "               PERSONAL EXPENSE DASHBOARD                   \n";
        std::cout << "============================================================\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << " Monthly Budget : " << std::setw(10) << monthlyBudget
                  << "  |  Total Spent : " << std::setw(10) << totalSpent << "\n";
        std::cout << " Remaining      : " << std::setw(10) << remaining
                  << "  |  Budget Used : " << std::setw(9) << percentUsed << "%\n";
        std::cout << "------------------------------------------------------------\n";

        
        std::cout << " SPENDING BY CATEGORY:\n";
        if (categoryTotals.empty()) {
            std::cout << "   (No expenses recorded yet)\n";
        } else {
            for (const auto& [cat, amt] : categoryTotals) {
                double share = (totalSpent > 0) ? (amt / totalSpent) * 100.0 : 0.0;
                int barLen = static_cast<int>(share / 5.0); 
                std::cout << "   " << std::left << std::setw(12) << cat
                          << " | " << std::string(barLen, '#') << std::string(20 - barLen, '.')
                          << " " << std::right << std::setw(6) << share << "% (" << amt << ")\n";
            }
        }

        
        std::cout << "------------------------------------------------------------\n";
        std::cout << " RECENT TRANSACTIONS:\n";
        std::cout << "   ID  | Date       | Category     | Note            | Amount\n";
        std::cout << "   ----+------------+--------------+-----------------+---------\n";
        for (size_t i = 0; i < records.size(); ++i) {
            std::cout << "   " << std::left << std::setw(3) << i + 1 << " | "
                      << std::setw(10) << records[i].date << " | "
                      << std::setw(12) << records[i].category << " | "
                      << std::setw(15) << records[i].note.substr(0, 15) << " | "
                      << std::right << std::setw(8) << records[i].amount << "\n";
        }
        std::cout << "============================================================\n";
    }
};

int main() {
    ExpenseDashboard app;
    int choice = 0;

    while (true) {
        app.renderDashboard();
        std::cout << " [1] Add Expense   [2] Set Budget   [3] Delete Entry   [4] Exit\n";
        std::cout << " Select option: ";
        if (!(std::cin >> choice)) break;

        if (choice == 1) {
            std::string date, cat, note;
            double amt;
            std::cout << " Date (YYYY-MM-DD): "; std::cin >> date;
            std::cout << " Category (Food/Bills/Travel/etc): "; std::cin >> cat;
            std::cin.ignore();
            std::cout << " Short Note: "; std::getline(std::cin, note);
            std::cout << " Amount: "; std::cin >> amt;
            app.addExpense(date, cat, note, amt);
        } else if (choice == 2) {
            double b;
            std::cout << " Enter New Monthly Budget: "; std::cin >> b;
            app.setBudget(b);
        } else if (choice == 3) {
            size_t id;
            std::cout << " Enter ID to delete: "; std::cin >> id;
            app.deleteExpense(id - 1);
        } else if (choice == 4) {
            break;
        }
    }
    return 0;
}
