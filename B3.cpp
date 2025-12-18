#include <stdio.h>
#include <string.h>

// Ð?nh nghia struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm in danh sách sinh viên du?i d?ng b?ng
void printStudents(struct Student students[], int count) {
    printf("\n");
    printf("+----+----------------------+-----+-------+\n");
    printf("| ID | Name                 | Age |  GPA  |\n");
    printf("+----+----------------------+-----+-------+\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-2d | %-20s | %-3d | %5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    printf("+----+----------------------+-----+-------+\n");
    printf("\n");
}

// Hàm luu danh sách sinh viên vào file
void saveToFile(struct Student students[], int count) {
    FILE *file = fopen("students.txt", "w");
    
    if (file == NULL) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    
    // Ghi header
    fprintf(file, "ID   Name   Age   GPA\n");
    
    // Ghi t?ng sinh viên
    for (int i = 0; i < count; i++) {
        fprintf(file, "%-4d %-6s %-4d %.1f\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    fclose(file);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

int main() {
    // Kh?i t?o 3 sinh viên
    struct Student students[3];
    
    // Sinh viên 1
    students[0].id = 1;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.75;
    
    // Sinh viên 2
    students[1].id = 2;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 19;
    students[1].gpa = 3.92;
    
    // Sinh viên 3
    students[2].id = 3;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 21;
    students[2].gpa = 3.68;
    
    // In danh sách sinh viên
    printf("=== DANH SACH SINH VIEN ===\n");
    printStudents(students, 3);
    
    // Luu danh sách vào file
    saveToFile(students, 3);
    
    return 0;
}
