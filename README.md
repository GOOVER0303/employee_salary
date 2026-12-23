# 员工工资管理系统（C++）

程序设计基础实验二课程设计。控制台菜单程序，用结构体数组存放员工信息，数据保存在文本文件 `employee.txt` 中，不使用 STL 容器和数据库。

## 编译与运行

```bash
g++ -std=c++11 -Wall -Wextra -o employee_salary employee_salary.cpp
./employee_salary                  # 默认读取 employee.txt
./employee_salary mydata.txt       # 指定其它数据文件
```

Windows 控制台下中文若显示为乱码，先执行 `chcp 65001` 切换代码页，或改用 `g++ -fexec-charset=GBK` 编译。

## 数据文件的读取与修改

程序的数据来源是一个文本文件，文件名保存在全局变量 `dataFile` 中，默认 `employee.txt`，启动时若带命令行参数则改用该路径。

| 环节 | 所用函数 | 文件打开方式 | 屏幕提示 |
| --- | --- | --- | --- |
| 读入 | `loadFromFile()` | `ifstream`，`>>` 逐字段读 | `已从数据文件 xxx 读入 N 条记录。` |
| 增加 | `addEmployee()` | `ofstream` + `ios::app` 追加 | `新记录已追加写入数据文件 xxx。` |
| 修改 | `modifyEmployee()` → `saveToFile()` | `ofstream` + `ios::trunc` 整体重写 | `已将 N 条记录写回数据文件 xxx。` |
| 查找 / 统计 / 排序 | `searchById()`、`deptAverage()`、`sortByNetPay()` | `ifstream` 只读 | 读入条数提示 |

追加前用 `endsWithNewline()` 检查文件末尾是否有换行符，没有则先补一个，避免新记录与最后一条粘连。

## 功能

| 序号 | 功能 | 说明 |
| --- | --- | --- |
| 1 | 增加员工信息 | 追加一条记录，检查人数上限与工号是否重复 |
| 2 | 修改员工信息 | 按工号定位记录，空闲字段回车保持原值，改完整体重写文件 |
| 3 | 统计部门平均工资 | 按部门名称筛选，输出名单、人数与平均工资 |
| 4 | 按工号查找 | 显示该员工全部信息（含实发工资） |
| 5 | 按实发工资排序显示 | 实发工资 = 应发工资 − 扣款合计，降序输出 |
| 0 | 退出系统 | 结束程序 |

菜单输入用 `switch` 按序号字符分派，多字符或非法输入提示后重新显示菜单。

## 数据文件

`employee.txt` 一行一条记录，字段以空格分隔：

```
380001 张晓波 业务部 5000 500
```

依次为工号（6 位）、姓名、部门、应发工资、扣款合计。初始 12 条记录覆盖业务部、技术部、财务部、市场部、人事部。

## 结构体

```cpp
struct employee {
    char id[7];             /* 工号，6 位数字 */
    char name[20];          /* 姓名 */
    char department[12];    /* 部门 */
    int  TotalPay;          /* 应发工资 */
    int  totaldeduction;    /* 扣款合计 */
};
```

题目原为 `id[6]`、`department[10]`：6 位工号需要 7 字节（含结束符），3 个汉字在 UTF-8 下占 9 字节，因此各放宽 1–2 字节，字段含义不变。

## 文件说明

- `employee_salary.cpp`：源程序，约 490 行
- `employee.txt`：测试数据
- `figure_main_flow.png`、`figure_data_flow.png`：主控流程图、模块与数据文件关系图
- `27.设计文档-员工工资管理系统.docx`：设计文档
- `程序设计基础课程设计报告-员工工资管理系统.docx`：课程设计报告
