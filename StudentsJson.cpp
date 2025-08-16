#include <iostream>
#include <fstream>
#include "json.hpp"
#include "hpdf.h"
#include <vector>

using json = nlohmann::json;
using namespace std;

struct Student {
    string name;
    int age;
    string grade;
};

void error_handler(HPDF_STATUS error_no, HPDF_STATUS detail_no, void* user_data) {
    cerr << "HPDF Error: " << error_no << ", detail: " << detail_no << endl;
}


int main() {

    // Load JSON data from file
    ifstream file("students.json");
    if (!file) {
        cerr << "Could not open the file!" << endl;
        return 1;
    }

    json j;
    file >> j;

    vector<Student> students;
    for (const auto& item : j) {
        Student student;
        student.name = item["name"];
        student.age = item["age"];
        student.grade = item["grade"];
        students.push_back(student);
    }

    HPDF_Doc pdf = HPDF_New(error_handler, nullptr);  // create new PDF object with error callback
    if (!pdf) {
        cerr << "Failed to create PDF" << endl;
        return 1;                      // exit if failed
    }


    HPDF_Page page = HPDF_AddPage(pdf);
    HPDF_Page_SetSize(page, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);

    HPDF_Font font = HPDF_GetFont(pdf, "Helvetica", nullptr);
    HPDF_Page_SetFontAndSize(page, font, 12);

    float startX = 50;
    float startY = 800;
    float rowHeight = 20;

    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page, startX, startY, "Name");
    HPDF_Page_TextOut(page, startX + 150, startY, "Age");
    HPDF_Page_TextOut(page, startX + 250, startY, "Grade");
    HPDF_Page_EndText(page);

    HPDF_Page_MoveTo(page, startX, startY - 5);
    HPDF_Page_LineTo(page, startX + 300, startY - 5);
    HPDF_Page_Stroke(page);

    float y = startY - rowHeight;
    for (const auto& s : students) {
        HPDF_Page_BeginText(page);
        HPDF_Page_TextOut(page, startX, y, s.name.c_str());          // student name
        HPDF_Page_TextOut(page, startX + 150, y, to_string(s.age).c_str());  // age as string
        HPDF_Page_TextOut(page, startX + 250, y, s.grade.c_str());   // grade
        HPDF_Page_EndText(page);
        y -= rowHeight;  // move to next row down
    }

    HPDF_SaveToFile(pdf, "students.pdf");
    HPDF_Free(pdf);  


    cout << "PDF created successfully :  students.pdf!" << endl;
    return 0;
}