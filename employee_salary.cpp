/*
 * 员工工资管理系统（C++ 版）
 * 程序设计基础实验二
 *
 * 功能：
 *   1. 增加员工信息（打开文件，追加新员工）
 *   2. 修改员工信息（读入全部记录，修改后重新写入 txt 文件）
 *   3. 统计指定部门员工的平均工资
 *   4. 根据工号查找某员工的信息
 *   5. 按实发工资从多到少显示全部员工（实发工资 = 应发工资 - 扣款合计）
 *   6. 退出系统
 *
 * 编译：g++ -std=c++11 -Wall -o employee_salary employee_salary.cpp
 * 运行：employee_salary.exe [数据文件]，省略时默认 employee.txt
 * 数据文件：每行一条记录，字段依次为工号、姓名、部门、应发工资、扣款合计
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstring>

using namespace std;

const int  MAX_EMP = 100;                  /* 员工人数上限 */
const char *DEFAULT_FILE = "employee.txt"; /* 默认数据文件 */
string      dataFile = DEFAULT_FILE;      /* 实际使用的数据文件，可由命令行参数指定 */

/* 员工记录结构体 */
struct employee {
    char id[7];              /* 工号，6 位数字 */
    char name[20];           /* 姓名 */
    char department[12];     /* 部门 */
    int  TotalPay;           /* 应发工资 */
    int  totaldeduction;     /* 扣款合计 */
};

/*--------------------------------------------------------------
 * 基本输入输出辅助函数
 *------------------------------------------------------------*/

/* 读入一行，去掉行尾的回车符；输入流结束返回 false */
bool readLine(string &line)
{
    if (!getline(cin, line)) {
        return false;
    }
    while (!line.empty() && line[line.size() - 1] == '\r') {
        line.erase(line.size() - 1);
    }
    return true;
}

/* 输出提示并读入一个字符串字段；超长或读入失败返回 false */
bool readField(const char *prompt, char *dst, int size)
{
    string line;

    cout << prompt;
    readLine(line);
    if (static_cast<int>(line.size()) >= size) {
        cout << "输入内容过长（最多 " << size - 1 << " 字节），本次操作取消。" << endl;
        return false;
    }
    strcpy(dst, line.c_str());
    return true;
}

/* 输出提示并读入一个整数；输入为空或非法时返回 defVal */
int readInt(const char *prompt, int defVal)
{
    string line;
    int    value;
    char   extra;

    cout << prompt;
    readLine(line);
    if (line.empty()) {
        return defVal;
    }
    istringstream iss(line);
    if (!(iss >> value) || (iss >> extra)) {
        cout << "输入无效，按 " << defVal << " 处理。" << endl;
        return defVal;
    }
    return value;
}

/* 计算字符串在等宽控制台上的显示宽度（UTF-8 编码，汉字占 2 列） */
int displayWidth(const char *s)
{
    int width = 0;

    for (int i = 0; s[i] != '\0'; ) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c >= 0xE0) {          /* 三字节汉字 */
            width += 2;
            i += 3;
        } else if (c >= 0x80) {   /* 其它多字节字符 */
            width += 2;
            i += 2;
        } else {
            width += 1;
            i += 1;
        }
    }
    return width;
}

/* 按显示宽度在右侧补空格，使含中文的单元格与表头对齐 */
string pad(const char *s, int width)
{
    string out(s);

    for (int i = displayWidth(s); i < width; i++) {
        out += ' ';
    }
    return out;
}

/* 计算实发工资 */
int netPay(const employee &e)
{
    return e.TotalPay - e.totaldeduction;
}

/* 打印一条员工记录（含实发工资） */
void printOne(const employee &e)
{
    cout << "工号：" << e.id << endl;
    cout << "姓名：" << e.name << endl;
    cout << "部门：" << e.department << endl;
    cout << "应发工资：" << e.TotalPay << " 元" << endl;
    cout << "扣款合计：" << e.totaldeduction << " 元" << endl;
    cout << "实发工资：" << netPay(e) << " 元" << endl;
}

/*--------------------------------------------------------------
 * 文件操作
 *------------------------------------------------------------*/

/* 把文件中的全部记录读入数组，返回读到的记录条数 */
int loadFromFile(employee emp[], const string &fileName)
{
    ifstream in(fileName);
    string   id, name, dept;
    int      pay, deduct;
    int      n = 0;

    if (!in) {
        cout << "提示：数据文件 " << fileName << " 不存在，本次按空表处理。" << endl;
        return 0;
    }
    while (n < MAX_EMP && (in >> id >> name >> dept >> pay >> deduct)) {
        strncpy(emp[n].id, id.c_str(), sizeof(emp[n].id) - 1);
        emp[n].id[sizeof(emp[n].id) - 1] = '\0';
        strncpy(emp[n].name, name.c_str(), sizeof(emp[n].name) - 1);
        emp[n].name[sizeof(emp[n].name) - 1] = '\0';
        strncpy(emp[n].department, dept.c_str(), sizeof(emp[n].department) - 1);
        emp[n].department[sizeof(emp[n].department) - 1] = '\0';
        emp[n].TotalPay = pay;
        emp[n].totaldeduction = deduct;
        n++;
    }
    cout << "已从数据文件 " << fileName << " 读入 " << n << " 条记录。" << endl;
    return n;
}

/* 把数组中的 n 条记录整体写回文件，成功返回 true */
bool saveToFile(const employee emp[], int n, const string &fileName)
{
    ofstream out(fileName, ios::trunc);

    if (!out) {
        cout << "错误：无法写入文件 " << fileName << "。" << endl;
        return false;
    }
    for (int i = 0; i < n; i++) {
        out << emp[i].id << ' ' << emp[i].name << ' ' << emp[i].department
            << ' ' << emp[i].TotalPay << ' ' << emp[i].totaldeduction << '\n';
    }
    out.close();
    cout << "已将 " << n << " 条记录写回数据文件 " << fileName << "。" << endl;
    return true;
}

/* 判断文件是否以换行符结尾，以便追加记录时不会与最后一行粘连 */
bool endsWithNewline(const string &fileName)
{
    ifstream in(fileName, ios::binary);
    char     last;

    if (!in) {
        return true;
    }
    in.seekg(0, ios::end);
    if (in.tellg() <= 0) {
        return true;
    }
    in.seekg(-1, ios::end);
    in.get(last);
    return (last == '\n');
}

/* 在数组中按工号查找，找到返回下标，否则返回 -1 */
int findById(const employee emp[], int n, const char *id)
{
    for (int i = 0; i < n; i++) {
        if (strcmp(emp[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/*--------------------------------------------------------------
 * 功能模块 1：增加员工信息
 *------------------------------------------------------------*/
void addEmployee()
{
    employee emp[MAX_EMP];
    employee one;
    int      n;

    n = loadFromFile(emp, dataFile);
    if (n >= MAX_EMP) {
        cout << "员工人数已达上限 " << MAX_EMP << " 人，无法继续添加。" << endl;
        return;
    }

    if (!readField("请输入工号：", one.id, sizeof(one.id))) {
        return;
    }
    if (one.id[0] == '\0') {
        cout << "工号不能为空，添加失败。" << endl;
        return;
    }
    if (findById(emp, n, one.id) >= 0) {
        cout << "工号 " << one.id << " 已存在，添加失败。" << endl;
        return;
    }

    if (!readField("请输入姓名：", one.name, sizeof(one.name))) {
        return;
    }
    if (!readField("请输入部门：", one.department, sizeof(one.department))) {
        return;
    }
    one.TotalPay = readInt("请输入应发工资：", 0);
    one.totaldeduction = readInt("请输入扣款合计：", 0);

    ofstream out(dataFile, ios::app);
    if (!out) {
        cout << "错误：无法打开数据文件 " << dataFile << "。" << endl;
        return;
    }
    if (!endsWithNewline(dataFile)) {
        out << '\n';
    }
    out << one.id << ' ' << one.name << ' ' << one.department
        << ' ' << one.TotalPay << ' ' << one.totaldeduction << '\n';
    out.close();

    cout << "新记录已追加写入数据文件 " << dataFile << "。" << endl;
    cout << "添加成功，当前员工总数为 " << n + 1 << " 人。" << endl;
    printOne(one);
}

/*--------------------------------------------------------------
 * 功能模块 2：修改员工信息
 *------------------------------------------------------------*/
void modifyEmployee()
{
    employee emp[MAX_EMP];
    char     buf[128];
    int      n, index;

    n = loadFromFile(emp, dataFile);
    if (n == 0) {
        cout << "数据文件中没有员工记录。" << endl;
        return;
    }

    if (!readField("请输入要修改的工号：", buf, sizeof(buf))) {
        return;
    }
    index = findById(emp, n, buf);
    if (index < 0) {
        cout << "未找到工号为 " << buf << " 的员工。" << endl;
        return;
    }

    cout << "当前记录如下：" << endl;
    printOne(emp[index]);
    cout << "（直接回车表示该字段保持不变）" << endl;

    cout << "姓名（" << emp[index].name << "）：";
    string line;
    readLine(line);
    if (!line.empty() && line.size() < sizeof(emp[index].name)) {
        strcpy(emp[index].name, line.c_str());
    }

    cout << "部门（" << emp[index].department << "）：";
    readLine(line);
    if (!line.empty() && line.size() < sizeof(emp[index].department)) {
        strcpy(emp[index].department, line.c_str());
    }

    emp[index].TotalPay = readInt("应发工资：", emp[index].TotalPay);
    emp[index].totaldeduction = readInt("扣款合计：", emp[index].totaldeduction);

    if (saveToFile(emp, n, dataFile)) {
        cout << "修改成功，修改后的记录如下：" << endl;
        printOne(emp[index]);
    }
}

/*--------------------------------------------------------------
 * 功能模块 3：统计 x 部门员工的平均工资
 *------------------------------------------------------------*/
void deptAverage()
{
    employee emp[MAX_EMP];
    char     dept[32];
    int      n, count = 0, sum = 0;

    n = loadFromFile(emp, dataFile);
    if (n == 0) {
        cout << "数据文件中没有员工记录。" << endl;
        return;
    }

    if (!readField("请输入部门名称：", dept, sizeof(dept))) {
        return;
    }

    cout << "部门【" << dept << "】的员工如下：" << endl;
    for (int i = 0; i < n; i++) {
        if (strcmp(emp[i].department, dept) == 0) {
            cout << "  " << pad(emp[i].id, 8) << pad(emp[i].name, 12)
                 << "应发 " << setw(6) << emp[i].TotalPay << " 元  扣款 "
                 << setw(5) << emp[i].totaldeduction << " 元  实发 "
                 << setw(6) << netPay(emp[i]) << " 元" << endl;
            sum += emp[i].TotalPay;
            count++;
        }
    }

    if (count == 0) {
        cout << "该部门没有员工，无法统计平均工资。" << endl;
        return;
    }
    cout << "部门【" << dept << "】共 " << count << " 人，应发工资总额 " << sum
         << " 元，平均工资 " << fixed << setprecision(2)
         << static_cast<double>(sum) / count << " 元。" << endl;
    cout.unsetf(ios::floatfield);
}

/*--------------------------------------------------------------
 * 功能模块 4：根据工号查找员工信息
 *------------------------------------------------------------*/
void searchById()
{
    employee emp[MAX_EMP];
    char     id[32];
    int      n, index;

    n = loadFromFile(emp, dataFile);
    if (n == 0) {
        cout << "数据文件中没有员工记录。" << endl;
        return;
    }

    if (!readField("请输入要查找的工号：", id, sizeof(id))) {
        return;
    }
    index = findById(emp, n, id);
    if (index < 0) {
        cout << "未找到工号为 " << id << " 的员工。" << endl;
        return;
    }
    cout << "查找结果：" << endl;
    printOne(emp[index]);
}

/*--------------------------------------------------------------
 * 功能模块 5：按实发工资从多到少显示全部员工
 *------------------------------------------------------------*/
void sortByNetPay()
{
    employee emp[MAX_EMP];
    employee tmp;
    int      n, i, j, maxIndex;

    n = loadFromFile(emp, dataFile);
    if (n == 0) {
        cout << "数据文件中没有员工记录。" << endl;
        return;
    }

    /* 选择排序：按实发工资从大到小 */
    for (i = 0; i < n - 1; i++) {
        maxIndex = i;
        for (j = i + 1; j < n; j++) {
            if (netPay(emp[j]) > netPay(emp[maxIndex])) {
                maxIndex = j;
            }
        }
        if (maxIndex != i) {
            tmp = emp[i];
            emp[i] = emp[maxIndex];
            emp[maxIndex] = tmp;
        }
    }

    cout << "按实发工资从多到少排序：" << endl;
    for (i = 0; i < 64; i++) {
        cout << '-';
    }
    cout << endl;
    cout << pad("工号", 10) << pad("姓名", 12) << pad("部门", 12)
         << pad("应发工资", 10) << pad("扣款合计", 10) << pad("实发工资", 10) << endl;
    for (i = 0; i < 64; i++) {
        cout << '-';
    }
    cout << endl;
    for (i = 0; i < n; i++) {
        cout << pad(emp[i].id, 10) << pad(emp[i].name, 12) << pad(emp[i].department, 12)
             << setw(10) << emp[i].TotalPay
             << setw(10) << emp[i].totaldeduction
             << setw(10) << netPay(emp[i]) << endl;
    }
    for (i = 0; i < 64; i++) {
        cout << '-';
    }
    cout << endl;
    cout << "共 " << n << " 条记录。" << endl;
}

/*--------------------------------------------------------------
 * 主控模块
 *------------------------------------------------------------*/
void printMenu()
{
    cout << endl;
    cout << "========== 员工工资管理系统 ==========" << endl;
    cout << "  1. 增加员工信息" << endl;
    cout << "  2. 修改员工信息" << endl;
    cout << "  3. 统计部门平均工资" << endl;
    cout << "  4. 按工号查找员工" << endl;
    cout << "  5. 按实发工资排序显示" << endl;
    cout << "  0. 退出系统" << endl;
    cout << "======================================" << endl;
    cout << "请选择功能（0-5）：";
}

int main(int argc, char *argv[])
{
    string choice;
    bool   running = true;

    if (argc > 1) {
        dataFile = argv[1];
    }
    cout << "数据文件：" << dataFile << "（启动时可用命令行参数指定其它文件）" << endl;

    while (running) {
        printMenu();
        readLine(choice);

        if (choice.size() != 1) {
            cout << "输入有误，请输入 0-5 之间的数字。" << endl;
            continue;
        }

        switch (choice[0]) {
        case '1':
            addEmployee();
            break;
        case '2':
            modifyEmployee();
            break;
        case '3':
            deptAverage();
            break;
        case '4':
            searchById();
            break;
        case '5':
            sortByNetPay();
            break;
        case '0':
            running = false;
            break;
        default:
            cout << "输入有误，请输入 0-5 之间的数字。" << endl;
            break;
        }
    }

    cout << "谢谢使用，系统已退出。" << endl;
    return 0;
}