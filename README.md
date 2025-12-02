# Student Fee Collection & Payment Tracking System

A comprehensive C-based system for managing student fee collection, payment tracking, and financial reporting in educational institutions.

## 📋 Table of Contents

- [Features](#features)
- [Prerequisites](#prerequisites)
- [Installation](#installation)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Data Persistence](#data-persistence)
- [Contributing](#contributing)
- [License](#license)

## ✨ Features

### Student Management
- **Add Students**: Register new students with personal details
- **View Students**: Display all registered students in a formatted table
- **Auto-generated IDs**: Unique student IDs assigned automatically

### Fee Management
- **Create Fees**: Assign various fee types (Tuition, Library, Sports, etc.) to students
- **Fee Tracking**: Monitor fee amounts, due dates, and payment status
- **Multiple Fee Types**: Support for different categories of fees

### Payment Processing
- **Record Payments**: Log payments with amounts, dates, and payment methods
- **Payment Methods**: Support for Cash, Bank Transfer, Cheque, etc.
- **Automatic Status Updates**: Fees are marked as paid when payments cover outstanding amounts

### Reporting & Analytics
- **Outstanding Fees Report**: View all unpaid fees across students
- **Payment History**: Detailed payment history for individual students
- **Fee Summary**: Total fees, payments, and outstanding amounts per student

### Data Management
- **Persistent Storage**: All data automatically saved to binary files
- **Data Loading**: Previous data loaded on program startup
- **Backup Safety**: Data preserved between program sessions

## 🔧 Prerequisites

- **GCC Compiler**: GNU C Compiler (gcc) installed on your system
- **Operating System**: Linux, macOS, or Windows with MinGW
- **Standard Libraries**: stdio.h, stdlib.h, string.h, time.h (included with standard C installations)

## 🚀 Installation

1. **Clone or Download** the repository:
   ```bash
   git clone https://github.com/cyberhelloff/student-fee-system.git
   cd student-fee-system
   ```

2. **Compile the Program**:
   ```bash
   gcc -o student_fee_system student_fee_system.c
   ```

3. **Run the Program**:
   ```bash
   ./student_fee_system
   ```

## 📖 Usage

### Main Menu Options

1. **Add Student** - Register a new student
2. **View Students** - Display all students
3. **Add Fee** - Create a fee for a student
4. **View Fees** - Display all fees with status
5. **Record Payment** - Log a payment transaction
6. **View Payments** - Display all payment records
7. **View Outstanding Fees** - Show unpaid fees
8. **View Payment History** - Detailed history for a student
9. **Save Data** - Manually save current data
0. **Exit** - Save and exit program

### Example Workflow

1. **Add a Student**:
   ```
   Enter student name: John Doe
   Enter student class: 10th Grade
   Enter contact information: john.doe@email.com
   ```

2. **Create a Fee**:
   ```
   Enter student ID: 1
   Enter fee type: Tuition
   Enter fee amount: 500.00
   Enter due date (YYYY-MM-DD): 2025-12-31
   ```

3. **Record a Payment**:
   ```
   Enter student ID: 1
   Enter payment amount: 500.00
   Enter payment method: Bank Transfer
   ```

## 📁 Project Structure

```
student-fee-system/
├── student_fee_system.c    # Main program file
├── README.md              # Project documentation
├── students.dat          # Student data file (auto-generated)
├── fees.dat              # Fee data file (auto-generated)
└── payments.dat          # Payment data file (auto-generated)
```

### File Descriptions

- **`student_fee_system.c`**: Complete source code with all functionality
- **`students.dat`**: Binary file containing student records
- **`fees.dat`**: Binary file containing fee records
- **`payments.dat`**: Binary file containing payment records

## 💾 Data Persistence

The system automatically saves all data to binary files:
- Data is loaded when the program starts
- Data is saved when you exit or manually save
- Files are created in the same directory as the executable
- Binary format ensures data integrity and fast loading

## 🔍 System Limitations

- **Maximum Records**:
  - Students: 1,000
  - Fees: 5,000
  - Payments: 10,000

- **String Lengths**:
  - Student Name: 100 characters
  - Class: 50 characters
  - Contact: 100 characters
  - Fee Type: 50 characters
  - Payment Method: 50 characters

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Development Guidelines

- Follow the existing code style and commenting conventions
- Test all new features thoroughly
- Update documentation for any new features
- Ensure code compiles without warnings

## 📝 Future Enhancements

- [ ] Search functionality for students and fees
- [ ] Export reports to CSV/PDF formats
- [ ] Email notifications for due fees
- [ ] Multi-user authentication system
- [ ] Graphical user interface (GUI)
- [ ] Database integration (SQLite/MySQL)
- [ ] Fee installment plans
- [ ] Discount and scholarship management


## 👥 Support

If you find this project helpful, please:
- ⭐ Star the repository
- 🐛 Report any bugs or issues
- 💡 Suggest new features
- 📖 Share with others who might benefit

## 🙏 Acknowledgments

- Built with standard C libraries
- Designed for educational institutions
- Open source and free to use

---

