#include "MainWindow.h"
#include "source.h"

#include <utility>
#include <QTime>
#include <QPushButton>
#include <QMessageBox>
#include <QComboBox>
#include <QString>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QTabWidget>
#include <QWidget>
#include <QPdfWriter>
#include <QTextDocument>
#include <iostream>

MainWindow::MainWindow()
{
    setWindowTitle("Stater Scheduler");
    resize(1000, 800);

    QTabWidget* tabs = new QTabWidget(this);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(tabs);

    QWidget* outputPage = new QWidget(this);

    tabs->addTab(centralWidget, "Create Schedule");
    tabs->addTab(outputPage, "View Schedule");

    scheduleBrowser = new QTextBrowser(outputPage);

    QVBoxLayout* outputLayout = new QVBoxLayout(outputPage);

    outputLayout->addWidget(scheduleBrowser);

    QPushButton* downloadButton = new QPushButton("Download PDF", outputPage);
    downloadButton->setGeometry(425, 720, 150, 40);

    QVBoxLayout* mainLayout =
        new QVBoxLayout(centralWidget);

    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    // Create employee tables
    checkerTable = createEmployeeTable();
    gmcTable = createEmployeeTable();
    ccTable = createEmployeeTable();
    janitorTable = createEmployeeTable(); // NEW

    // Create employee sections
    QGroupBox* checkerGroup = new QGroupBox("Checkers");
    QGroupBox* gmcGroup = new QGroupBox("GMCs");
    QGroupBox* ccGroup = new QGroupBox("Courtesy Clerks");
    QGroupBox* janitorGroup = new QGroupBox("Janitors"); // NEW

    QVBoxLayout* checkerLayout =
        new QVBoxLayout(checkerGroup);

    QVBoxLayout* gmcLayout =
        new QVBoxLayout(gmcGroup);

    QVBoxLayout* ccLayout =
        new QVBoxLayout(ccGroup);

    // NEW
    QVBoxLayout* janitorLayout =
        new QVBoxLayout(janitorGroup);

    // Create add employee buttons
    QPushButton* addChecker =
        new QPushButton("+ Add Employee");

    QPushButton* addGMC =
        new QPushButton("+ Add Employee");

    QPushButton* addCC =
        new QPushButton("+ Add Employee");

    // NEW
    QPushButton* addJanitor =
        new QPushButton("+ Add Employee");

    // Add widgets to Checker section
    checkerLayout->addWidget(checkerTable);
    checkerLayout->addWidget(addChecker);

    // Add widgets to GMC section
    gmcLayout->addWidget(gmcTable);
    gmcLayout->addWidget(addGMC);

    // Add widgets to Courtesy Clerk section
    ccLayout->addWidget(ccTable);
    ccLayout->addWidget(addCC);

    // Add widgets to Janitor section (NEW)
    janitorLayout->addWidget(janitorTable);
    janitorLayout->addWidget(addJanitor);

    // Connect add employee buttons
    connect(addChecker, &QPushButton::clicked,
        this, [this]()
    {
        addEmployeeRow(checkerTable);
    });

    connect(addGMC, &QPushButton::clicked,
        this, [this]()
    {
        addEmployeeRow(gmcTable);
    });

    connect(addCC, &QPushButton::clicked,
        this, [this]()
    {
        addEmployeeRow(ccTable);
    });

    // NEW
    connect(addJanitor, &QPushButton::clicked,
        this, [this]()
    {
        addEmployeeRow(janitorTable);
    });

    // Add employee sections to main window
    mainLayout->addWidget(checkerGroup);
    mainLayout->addWidget(gmcGroup);
    mainLayout->addWidget(ccGroup);
    mainLayout->addWidget(janitorGroup); // NEW

    // Create submit button
    QPushButton* submitButton =
        new QPushButton("Submit Employees");

    submitButton->setObjectName("submitButton");
    submitButton->setMinimumHeight(40);

    mainLayout->addWidget(submitButton);

    connect(submitButton, &QPushButton::clicked,
        this, &MainWindow::submitEmployees);

    connect(downloadButton, &QPushButton::clicked,
        this, &MainWindow::downloadPDF);


    setStyleSheet(R"(

        QGroupBox {
            font-size: 16px;
            font-weight: bold;
            border: 1px solid #cccccc;
            border-radius: 8px;
            margin-top: 14px;
            padding-top: 10px;
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 5px;
        }

        QPushButton {
            background-color: #2563eb;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 8px;
            font-size: 13px;
        }

        QPushButton:hover {
            background-color: #1d4ed8;
        }

        QPushButton:pressed {
            background-color: #1e40af;
        }

        QPushButton#submitButton {
            background-color: #15803d;
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton#submitButton:hover {
            background-color: #166534;
        }

        QPushButton#submitButton:pressed {
            background-color: #14532d;
        }

        QTableWidget {
            border: 1px solid #cccccc;
            border-radius: 5px;
            gridline-color: #cccccc;
            font-size: 13px;
        }

        QComboBox {
            padding: 4px;
            border: none;
            font-size: 13px;
        }

        QHeaderView::section {
            padding: 6px;
            font-weight: bold;
        }

    )");
}

QTableWidget* MainWindow::createEmployeeTable()
{
    // Start with zero rows and three columns
    QTableWidget* table = new QTableWidget(0, 3);

    table->setHorizontalHeaderLabels({
        "Employee Name",
        "Time In",
        "Time Out"
    });

    // Make columns fill available space
    table->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    // Set default row height
    table->verticalHeader()->setDefaultSectionSize(35);

    return table;
}


void MainWindow::addEmployeeRow(QTableWidget* table)
{
    int row = table->rowCount();

    table->insertRow(row);

    // Employee dropdown
    QComboBox* nameInput = new QComboBox();

    nameInput->setEditable(true);
    nameInput->setFrame(false);
    nameInput->addItem("Select employee");
    nameInput->addItems(getEmployees());

    // Start time dropdown
    QComboBox* timeIn = new QComboBox();

    timeIn->setEditable(true);
    timeIn->setFrame(false);
    timeIn->addItem("Select start time");
    timeIn->addItems(getStartTimes());

    // End time dropdown
    QComboBox* timeOut = new QComboBox();

    timeOut->setEditable(true);
    timeOut->setFrame(false);
    timeOut->addItem("Select end time");
    timeOut->addItems(getEndTimes());

    // Insert dropdowns into the new row
    table->setCellWidget(row, 0, nameInput);
    table->setCellWidget(row, 1, timeIn);
    table->setCellWidget(row, 2, timeOut);

    // Scroll to newly added employee
    table->scrollToBottom();
}


bool MainWindow::readEmployeeTable(
    QTableWidget* table,
    const QString& type,
    std::vector<Checker>& newCheckers,
    std::vector<GMC>& newGMCs,
    std::vector<CourtesyClerk>& newCCs)
{
    for (int row = 0; row < table->rowCount(); row++)
    {
        QComboBox* nameInput =
            qobject_cast<QComboBox*>(
                table->cellWidget(row, 0));

        QComboBox* timeIn =
            qobject_cast<QComboBox*>(
                table->cellWidget(row, 1));

        QComboBox* timeOut =
            qobject_cast<QComboBox*>(
                table->cellWidget(row, 2));

        if (!nameInput || !timeIn || !timeOut)
        {
            continue;
        }

        // Retrieve selected values
        QString name =
            nameInput->currentText().trimmed();

        QString start =
            timeIn->currentText().trimmed();

        QString end =
            timeOut->currentText().trimmed();

        // Skip empty employee rows
        if (name.isEmpty() || name == "Select employee")
        {
            continue;
        }

        // Validate selected times
        if (start.isEmpty() ||
            start == "Select start time" ||
            end.isEmpty() ||
            end == "Select end time")
        {
            QMessageBox::warning(
                this,
                "Missing Information",
                "Please enter both times for " + name
            );

            return false;
        }

        // Convert entered times to QTime
        QTime startTime =
            QTime::fromString(start, "h:map");

        QTime endTime =
            QTime::fromString(end, "h:map");

        // Validate time formatting
        if (!startTime.isValid() || !endTime.isValid())
        {
            QMessageBox::warning(
                this,
                "Invalid Time",
                "Invalid time entered for " + name
            );

            return false;
        }

        // Convert values to standard strings
        std::string employeeName =
            name.toStdString();

        std::string employeeStart =
            startTime.toString("HH:mm").toStdString();

        std::string employeeEnd =
            endTime.toString("HH:mm").toStdString();

        // Add employee to corresponding vector
        if (type == "Checker")
        {
            getChecker(
                newCheckers,
                employeeName,
                employeeStart,
                employeeEnd
            );
        }
        else if (type == "GMC")
        {
            getGMC(
                newGMCs,
                employeeName,
                employeeStart,
                employeeEnd
            );
        }
        else if (type == "Courtesy Clerk")
        {
            getCC(
                newCCs,
                employeeName,
                employeeStart,
                employeeEnd
            );
        }
    }

    return true;
}


void MainWindow::submitEmployees()
{
    std::vector<Checker> newCheckers;
    std::vector<GMC> newGMCs;
    std::vector<CourtesyClerk> newCCs;

    std::vector<assignments> hold_assignments;
    std::vector<Janitor> hold_Janitors;

    // Read Checker table
    if (!readEmployeeTable(
        checkerTable,
        "Checker",
        newCheckers,
        newGMCs,
        newCCs))
    {
        return;
    }

    // Read GMC table
    if (!readEmployeeTable(
        gmcTable,
        "GMC",
        newCheckers,
        newGMCs,
        newCCs))
    {
        return;
    }

    // Read Courtesy Clerk table
    if (!readEmployeeTable(
        ccTable,
        "Courtesy Clerk",
        newCheckers,
        newGMCs,
        newCCs))
    {
        return;
    }

    // Update employee vectors after validation
    hold_Checker = std::move(newCheckers);
    hold_GMC = std::move(newGMCs);
    hold_CC = std::move(newCCs);

    // Generate assignments
    fillAssignments(
        hold_assignments,
        hold_GMC,
        hold_CC,
        hold_Janitors
    );
    
    QTextDocument* finalSchedule = scheduleBrowser->document();

    finalSchedule->clear();

    // Print generated schedule
    print(
        hold_Checker,
        hold_GMC,
        hold_CC,
        hold_Janitors,
        hold_assignments,
	finalSchedule
    );

    // Display confirmation
    QMessageBox::information(
        this,
        "Employees Submitted",
        QString(
            "Checkers: %1\n"
            "GMCs: %2\n"
            "Courtesy Clerks: %3"
        )
        .arg(hold_Checker.size())
        .arg(hold_GMC.size())
        .arg(hold_CC.size())
    );
}

void MainWindow::downloadPDF()
{
    {
        QPdfWriter outputPdf("Schedule.pdf");

        QTextDocument* document = scheduleBrowser->document();

        document->print(&outputPdf);
    }

    QMessageBox::information(
        this,
        "Download Complete",
        "PDF saved as Schedule.pdf"
    );
}
