#include <iostream>
#include <fstream>
#include "json.hpp"
#include "hpdf.h"
#include <vector>
#include "qrcodegen.hpp"

using json = nlohmann::json;
using namespace qrcodegen;
using namespace std;

struct Student {
    string name;       // Student's name
    int math;          // Math grade
    int science;       // Science grade
    int english;       // English grade
    string profile;    // Link to student's profile (for QR code)
};

void error_handler(HPDF_STATUS error_no, HPDF_STATUS detail_no, void* user_data) {
    cerr << "HPDF Error: " << error_no << ", detail: " << detail_no << endl;
}

void draw_qr_code(HPDF_Page page, float x, float y , const QrCode &qr, float size ) {
    int qr_size = qr.getSize(); 
    float scale = size / qr_size; 

    for (int row = 0; row < qr_size; row++) {
        for (int col = 0; col < qr_size; col++) {
            if (qr.getModule(col, row)) { // If the module is dark
                HPDF_Page_Rectangle(page, 
                                    x + col * scale, 
                                    y + (qr_size -1 -row) * scale, 
                                    scale, 
                                    scale);
                HPDF_Page_Fill(page);
            }
        }
    }  
}

int main(){

// Load JSON data from file
    ifstream file("studentprofiles.json");
    if (!file) {
        cerr << "Could not open the file!" << endl;
        return 1;
    }

    json students_json;
    file >> students_json;
    vector<Student> students;
    for (const auto& item : students_json) {
        Student student;
        student.name = item["name"];
        student.math = item["math"];
        student.science = item["science"];
        student.english = item["english"];
        student.profile = item["profile"];
        students.push_back(student);
    }

   HPDF_Doc pdf = HPDF_New(error_handler, nullptr);  // create new PDF object with error callback
    if (!pdf) {
        cerr << "Failed to create PDF" << endl;
        return 1;                      // exit if failed
    }

    HPDF_Font font = HPDF_GetFont(pdf, "Helvetica", nullptr);
    
    for (const auto& s : students) {

        HPDF_Page page = HPDF_AddPage(pdf); // Add a new page
        HPDF_Page_SetSize(page, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT); // Set page size
        HPDF_Page_SetFontAndSize(page, font, 18); // Set font size for title


        // Draw student name
        HPDF_Page_BeginText(page);
        HPDF_Page_TextOut(page, 50, 800, s.name.c_str());
        HPDF_Page_EndText(page);

        // Draw student grades
        HPDF_Page_SetFontAndSize(page, font, 14);
        HPDF_Page_BeginText(page);
        HPDF_Page_TextOut(page, 50, 760, ("Math: " + to_string(s.math)).c_str());
        HPDF_Page_TextOut(page, 50, 740, ("Science: " + to_string(s.science)).c_str());
        HPDF_Page_TextOut(page, 50, 720, ("English: " + to_string(s.english)).c_str());
        HPDF_Page_EndText(page);

        // Generate QR code for student profile
        QrCode qr = QrCode::encodeText(s.profile.c_str(), QrCode::Ecc::MEDIUM);
        draw_qr_code(page, 400, 700, qr, 150); // Draw QR code at specified position

    }

        HPDF_SaveToFile(pdf, "report_cards.pdf");
        HPDF_Free(pdf); // Free the PDF object

        cout << "Report cards generated successfully." << endl;

    return 0;  // Placeholder for main function
}
