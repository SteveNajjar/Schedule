#include "source.h"
#include "Janitor.h"
#include "Helper.h"

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <QPdfWriter>
#include <QTextCursor>



#ifndef QT_FRONTEND_BUILD
int main()
{
	std::vector<GMC> hold_GMC;
	std::vector<CourtesyClerk> hold_CC;
	std::vector<Janitor> hold_Janitors;
	std::vector<Checker> hold_Checker;
	std::vector<assignments> hold_assignments;

	getChecker(hold_Checker);
	getGMC(hold_GMC);
	getCC(hold_CC);
	getJanitors(hold_Janitors);

	// Coordinate breaks among employees in the same position. Breaks for
	// different positions are allowed to overlap.
	std::vector<Helper::BreakSchedule> breakSchedules;
	for (auto &checker : hold_Checker)
		breakSchedules.push_back({Helper::toMinutes(checker.timeIn), Helper::toMinutes(checker.timeOut), 0,
		                          &checker.breakOne, &checker.lunch, &checker.breakTwo});
	for (auto &gmc : hold_GMC)
		breakSchedules.push_back({Helper::toMinutes(gmc.timeIn), Helper::toMinutes(gmc.timeOut), 1,
		                          &gmc.breakOne, &gmc.lunch, &gmc.breakTwo});
	for (auto &cc : hold_CC)
		breakSchedules.push_back({Helper::toMinutes(cc.timeIn), Helper::toMinutes(cc.timeOut), 2,
		                          &cc.breakOne, &cc.lunch, &cc.breakTwo});
	for (auto &janitor : hold_Janitors)
		breakSchedules.push_back({Helper::toMinutes(janitor.timeIn), Helper::toMinutes(janitor.timeOut), 3,
		                          &janitor.breakOne, &janitor.lunch, &janitor.breakTwo});
	Helper::avoidBreakOverlaps(breakSchedules);

	fillAssignments(hold_assignments, hold_GMC, hold_CC, hold_Janitors);
	print(hold_Checker, hold_GMC, hold_CC, hold_Janitors, hold_assignments);
	return 0;
}

#endif

void getChecker(
    std::vector<Checker>& hold_Checker,
    const std::string& name,
    const std::string& timeIn,
    const std::string& timeOut
)
{
    int checkstand = 1;

    for (const Checker& checker : hold_Checker)
    {
        if (checker.checkstand >= checkstand)
        {
            checkstand = checker.checkstand + 1;
        }
    }

    hold_Checker.push_back(Checker(name, checkstand, timeIn, timeOut));
}
void getGMC(
    std::vector<GMC>& hold_GMC,
    const std::string& name,
    const std::string& timeIn,
    const std::string& timeOut
)
{
    hold_GMC.push_back(GMC(name, timeIn, timeOut));
}

void getCC(
    std::vector<CourtesyClerk>& hold_CC,
    const std::string& name,
    const std::string& timeIn,
    const std::string& timeOut
)
{
    hold_CC.push_back(CourtesyClerk(name, timeIn, timeOut));
}

void getCC(std::vector<CourtesyClerk> & hold_CC)
{
		int dailyNum = 0;

		std::string name = " ";
		std::string timeIn = " ";
		std::string timeOut = " ";

	std::cout << "Enter number of Courtesy clerks today: " << std::endl;
	std::cin >> dailyNum;
	std::cin.ignore();

	std::cout << "Populate Courtesy Clerk information: " << std::endl;

	for(int i = 0; i < dailyNum; i++)
	{
		std::cout << "Enter name: " << std::endl;
		std::getline(std::cin, name);

		std::cout << "Enter time in (in military time, ex 6:30 or 18:30)" << std::endl;
		std::getline(std::cin, timeIn);

		std::cout << "Enter time out (in military time, ex 6:30 or 18:30)" << std::endl;
		std::getline(std::cin, timeOut);

		hold_CC.push_back(CourtesyClerk(name, timeIn, timeOut));
		std::cout << std::endl;
	}
}

void getJanitors(std::vector<Janitor> &hold_Janitors)
{
	int dailyNum = 0;
	std::string name;
	std::string timeIn;
	std::string timeOut;

	std::cout << "Enter number of Janitors today: " << std::endl;
	std::cin >> dailyNum;
	std::cin.ignore();

	for (int i = 0; i < dailyNum; ++i)
	{
		std::cout << "Enter janitor name: " << std::endl;
		std::getline(std::cin, name);
		std::cout << "Enter time in (24-hour time, e.g. 06:00): " << std::endl;
		std::getline(std::cin, timeIn);
		std::cout << "Enter time out (24-hour time, e.g. 14:30): " << std::endl;
		std::getline(std::cin, timeOut);

		hold_Janitors.emplace_back(name, timeIn, timeOut);
	}
}

void fillAssignments(std::vector<assignments> &hold_assignments,
					 const std::vector<GMC> &hold_GMC,
					 const std::vector<CourtesyClerk> &hold_CC,
					 const std::vector<Janitor> &hold_Janitors)
{
	// Build one common list so each hour can choose from all eligible staff.
	struct Worker
	{
		std::string name;
		int start;
		int end;
		bool isJanitor;
	};
	std::vector<Worker> workers;
	for (const auto &gmc : hold_GMC)
		workers.push_back({gmc.name, Helper::toMinutes(gmc.timeIn), Helper::toMinutes(gmc.timeOut), false});
	for (const auto &cc : hold_CC)
		workers.push_back({cc.name, Helper::toMinutes(cc.timeIn), Helper::toMinutes(cc.timeOut), false});
	for (const auto &janitor : hold_Janitors)
		workers.push_back({janitor.name, Helper::toMinutes(janitor.timeIn),
		                   Helper::toMinutes(janitor.timeOut), true});

	hold_assignments.clear();
	std::vector<int> cartsCounts(workers.size(), 0);
	std::vector<int> sweepsCounts(workers.size(), 0);
	std::vector<int> goBacksCounts(workers.size(), 0);
	int lastCarts = -1;
	int lastSweeps = -1;
	int lastGoBacks = -1;
	const auto appendName = [](std::string &field, const std::string &name)
	{
		if (field != " ")
			field += ", ";
		else field.clear();
			field += name;
	};

	for (int hour = 6; hour < 23; ++hour)
	{
		const int hourStart = hour * 60;
		const int hourEnd = hourStart + 60;
		std::vector<int> availableStaff;
		for (std::size_t i = 0; i < workers.size(); ++i)
		{
			const int overlapStart = std::max(workers[i].start, hourStart);
			const int overlapEnd = std::min(workers[i].end, hourEnd);
			// Schedule only staff who cover at least half of this hour. This
			// avoids assigning a whole hourly slot to someone on shift for only
			// a few minutes at the edge of the hour.
			if (overlapEnd - overlapStart >= 30)
				availableStaff.push_back(static_cast<int>(i));
		}

		assignments assign;
		std::vector<bool> assignedToTask(workers.size(), false);
		std::vector<int> janitorsOnShift;
		std::vector<int> otherStaff;
		for (int index : availableStaff)
		{
			if (workers[index].isJanitor)
			{
				janitorsOnShift.push_back(index);
				appendName(assign.sweeps, workers[index].name);
				assignedToTask[index] = true;
			}
			else
			{
				otherStaff.push_back(index);
			}
		}

		// Pick the least-used eligible employee. First avoid both someone
		// already assigned this hour and the person who did this task last hour.
		// If that leaves nobody, allow the previous worker; only share tasks
		// when there is no other eligible employee.
		const auto chooseStaff = [&](const std::vector<int> &candidates,
								 const std::vector<int> &alreadyUsed,
								 const std::vector<int> &taskCounts,
								 int previousWorker)
		{
			const auto pick = [&](bool allowPrevious, bool allowUsed)
			{
				int selected = -1;
				for (int candidate : candidates)
				{
					const bool alreadyAssigned = std::find(alreadyUsed.begin(), alreadyUsed.end(), candidate) != alreadyUsed.end();
					if (!allowUsed && alreadyAssigned) continue;
					if (!allowPrevious && candidate == previousWorker) continue;
					if (selected == -1 || taskCounts[candidate] < taskCounts[selected])
						selected = candidate;
				}
				return selected;
			};

			int selected = pick(false, false);
			if (selected == -1) selected = pick(true, false);
			if (selected == -1) selected = pick(true, true);
			return selected;
		};

		std::vector<int> used;
		const int carts = chooseStaff(otherStaff, used, cartsCounts, lastCarts);
		if (carts >= 0)
		{
			assign.carts = workers[carts].name;
			assignedToTask[carts] = true;
			used.push_back(carts);
			++cartsCounts[carts];
			lastCarts = carts;
		}

		if (janitorsOnShift.empty())
		{
			// Without a janitor, the sweeper also handles go-backs.
			const int sweeper = chooseStaff(otherStaff, used, sweepsCounts, lastSweeps);
			if (sweeper >= 0)
			{
				assign.sweeps = workers[sweeper].name;
				assign.goBacks = workers[sweeper].name;
				assignedToTask[sweeper] = true;
				++sweepsCounts[sweeper];
				++goBacksCounts[sweeper];
				lastSweeps = sweeper;
				lastGoBacks = sweeper;
			}
		}
		else
		{
			// A janitor remains on sweeps. Assign go-backs to a different,
			// non-janitor employee; avoid the carts person when possible.
			const int goBacks = chooseStaff(otherStaff, used, goBacksCounts, lastGoBacks);
			if (goBacks >= 0)
			{
				assign.goBacks = workers[goBacks].name;
				assignedToTask[goBacks] = true;
				used.push_back(goBacks);
				++goBacksCounts[goBacks];
				lastGoBacks = goBacks;
			}
		}

		// Any available non-janitor who did not get carts, sweeps, or go-backs
		// is assigned to bagging. Janitors stay dedicated to sweeps.
		for (int index : otherStaff)
		{
			if (!assignedToTask[index])
			{
				appendName(assign.bagging, workers[index].name);
			}
		}
		hold_assignments.push_back(assign);
	}
}

QTextTable* createTable(QTextCursor &cursor,
                        const QString &title,
			const QStringList &headers,
			int employeeCount)
{
    cursor.movePosition(QTextCursor::End);

    // Format section title
    QTextCharFormat titleFormat;
    titleFormat.setFontPointSize(14);
    titleFormat.setFontWeight(QFont::Bold);

    cursor.insertBlock();
    cursor.insertText(title, titleFormat);
    cursor.insertBlock();

    // Format table
    QTextTableFormat tableFormat;
    tableFormat.setBorder(1);
    tableFormat.setCellPadding(6);
    tableFormat.setCellSpacing(0);
    tableFormat.setBorderBrush(QColor("#808080"));
    tableFormat.setWidth(
	QTextLength(QTextLength::PercentageLength, 100)
    );

    tableFormat.setHeaderRowCount(1);

    // Additional row for column headers
    QTextTable* table = cursor.insertTable(
	employeeCount + 1,
	headers.size(),
	tableFormat
    );

    // Populate header row
    for (int col = 0; col < headers.size(); col++)
    {
	QTextTableCell cell = table->cellAt(0, col);

	QTextCharFormat headerFormat;
	headerFormat.setBackground(QColor("#34495e"));
	headerFormat.setForeground(QColor("#ffffff"));
	headerFormat.setFontWeight(QFont::Bold);

	cell.setFormat(headerFormat);

	cell.firstCursorPosition().insertText(
	    headers[col],
	    headerFormat
	);
    }

    return table;
}

QString formatTime(const std::string &time)
{
    QString qtTime = QString::fromStdString(time).trimmed();

    if (qtTime.isEmpty())
        return "N/A";

    QTime convertedTime = QTime::fromString(qtTime, "H:mm");

    if (!convertedTime.isValid())
        return qtTime;

    return convertedTime.toString("h:mm AP");
}

void print(const std::vector<Checker> &hold_Checker,
           const std::vector<GMC> &hold_GMC,
           const std::vector<CourtesyClerk> &hold_CC,
           const std::vector<Janitor> &hold_Janitors,
           const std::vector<assignments> &hold_assignments,
           QTextDocument* finalSchedule)
{
    if (!finalSchedule)
        return;

    finalSchedule->clear();

    QTextCursor cursor(finalSchedule);

    // DOCUMENT TITLE

    QTextCharFormat titleFormat;
    titleFormat.setFontPointSize(20);
    titleFormat.setFontWeight(QFont::Bold);

    cursor.insertText("Daily Employee Schedule", titleFormat);
    cursor.insertBlock();


    // CHECKERS

    QTextTable* checkerTable = createTable(
        cursor,
        "Checkers",
        {"Name", "Checkstand", "Time In", "Time Out"},
        hold_Checker.size()
    );

    for (int i = 0; i < hold_Checker.size(); i++)
    {
        const auto &checker = hold_Checker[i];
        int row = i + 1;

        checkerTable->cellAt(row, 0).firstCursorPosition()
            .insertText(QString::fromStdString(checker.name));

        checkerTable->cellAt(row, 1).firstCursorPosition()
            .insertText(QString::number(checker.checkstand));

        checkerTable->cellAt(row, 2).firstCursorPosition()
            .insertText(formatTime(checker.timeIn));

        checkerTable->cellAt(row, 3).firstCursorPosition()
            .insertText(formatTime(checker.timeOut));
    }


    // GMC

    QTextTable* gmcTable = createTable(
        cursor,
        "GMC",
        {"Name", "Time In", "Time Out"},
        hold_GMC.size()
    );

    for (int i = 0; i < hold_GMC.size(); i++)
    {
        const auto &gmc = hold_GMC[i];
        int row = i + 1;

        gmcTable->cellAt(row, 0).firstCursorPosition()
            .insertText(QString::fromStdString(gmc.name));

        gmcTable->cellAt(row, 1).firstCursorPosition()
            .insertText(formatTime(gmc.timeIn));

        gmcTable->cellAt(row, 2).firstCursorPosition()
            .insertText(formatTime(gmc.timeOut));
    }


    // COURTESY CLERKS

    QTextTable* ccTable = createTable(
        cursor,
        "Courtesy Clerks",
        {"Name", "Time In", "Time Out"},
        hold_CC.size()
    );

    for (int i = 0; i < hold_CC.size(); i++)
    {
        const auto &cc = hold_CC[i];
        int row = i + 1;

        ccTable->cellAt(row, 0).firstCursorPosition()
            .insertText(QString::fromStdString(cc.name));

        ccTable->cellAt(row, 1).firstCursorPosition()
            .insertText(formatTime(cc.timeIn));

        ccTable->cellAt(row, 2).firstCursorPosition()
            .insertText(formatTime(cc.timeOut));
    }


    // JANITORS

    QTextTable* janitorTable = createTable(
        cursor,
        "Janitors",
        {"Name", "Time In", "Time Out"},
        hold_Janitors.size()
    );

    for (int i = 0; i < hold_Janitors.size(); i++)
    {
        const auto &janitor = hold_Janitors[i];
        int row = i + 1;

        janitorTable->cellAt(row, 0).firstCursorPosition()
            .insertText(QString::fromStdString(janitor.name));

        janitorTable->cellAt(row, 1).firstCursorPosition()
            .insertText(formatTime(janitor.timeIn));

        janitorTable->cellAt(row, 2).firstCursorPosition()
            .insertText(formatTime(janitor.timeOut));
    }


    // CHECKER BREAKS

    QTextTable* breakTable = createTable(
        cursor,
        "Checker Break Schedule",
        {"Name", "Break One", "Lunch", "Break Two"},
        hold_Checker.size()
    );

    for (int i = 0; i < hold_Checker.size(); i++)
    {
        const auto &checker = hold_Checker[i];
        int row = i + 1;

        breakTable->cellAt(row, 0).firstCursorPosition()
            .insertText(QString::fromStdString(checker.name));

        breakTable->cellAt(row, 1).firstCursorPosition()
            .insertText(formatTime(checker.breakOne));

        breakTable->cellAt(row, 2).firstCursorPosition()
            .insertText(formatTime(checker.lunch));

        breakTable->cellAt(row, 3).firstCursorPosition()
            .insertText(formatTime(checker.breakTwo));
    }


    // HOURLY ASSIGNMENTS

    QTextTable* assignmentTable = createTable(
        cursor,
        "Hourly Assignments",
        {"Hour", "Carts", "Sweeps", "Go-backs", "Bagging"},
        hold_assignments.size()
    );

    for (int i = 0; i < hold_assignments.size(); i++)
    {
        const auto &assignment = hold_assignments[i];

        int hour = 6 + i;
        int row = i + 1;

        QString timeRange =
            formatTime(std::to_string(hour % 24) + ":00") +
            " - " +
            formatTime(std::to_string((hour + 1) % 24) + ":00");

        assignmentTable->cellAt(row, 0).firstCursorPosition()
            .insertText(timeRange);

        assignmentTable->cellAt(row, 1).firstCursorPosition()
            .insertText(QString::fromStdString(assignment.carts));

        assignmentTable->cellAt(row, 2).firstCursorPosition()
            .insertText(QString::fromStdString(assignment.sweeps));

        assignmentTable->cellAt(row, 3).firstCursorPosition()
            .insertText(QString::fromStdString(assignment.goBacks));

        assignmentTable->cellAt(row, 4).firstCursorPosition()
            .insertText(QString::fromStdString(assignment.bagging));
    }
}
