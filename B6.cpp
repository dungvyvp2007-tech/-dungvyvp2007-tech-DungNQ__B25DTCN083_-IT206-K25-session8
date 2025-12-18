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

// Hàm d?c danh sách sinh viên t? file
int loadFromFile(struct Student students[], int maxCount) {
    FILE *file = fopen("students.txt", "r");
    
    if (file == NULL) {
        printf("Khong the mo file de doc!\n");
        return 0;
    }
    
    char line[200];
    int count = 0;
    
    // B? qua dòng header
    if (fgets(line, sizeof(line), file) != NULL) {
        // Ð?c dòng header nhung không x? lý
    }
    
    // Ð?c t?ng dòng d? li?u
    while (count < maxCount && fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%d %s %d %f", 
                   &students[count].id,
                   students[count].name,
                   &students[count].age,
                   &students[count].gpa) == 4) {
            count++;
        }
    }
    
    fclose(file);
    return count;
}

// Hàm in danh sách sinh viên theo d?nh d?ng don gi?n
void printStudentsSimple(struct Student students[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
}

/**
 * Tìm ki?m sinh viên theo ID trong danh sách
 * 
 * @param students M?ng ch?a danh sách sinh viên
 * @param count S? lu?ng sinh viên trong danh sách
 * @param id ID c?a sinh viên c?n tìm
 * @return Con tr? d?n struct Student n?u tìm th?y, NULL n?u không tìm th?y ho?c ID không h?p l?
 * 
 * Hàm này s? tìm ki?m sinh viên có ID trùng kh?p trong danh sách.
 * N?u ID là s? âm, hàm s? tr? v? NULL ngay l?p t?c.
 * N?u không tìm th?y sinh viên v?i ID tuong ?ng, hàm tr? v? NULL.
 */
struct Student* searchStudentByID(struct Student students[], int count, int id) {
    // Ki?m tra ID không h?p l? (s? âm)
    if (id < 0) {
        return NULL;
    }
    
    // Tìm ki?m trong danh sách
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    
    // Không tìm th?y
    return NULL;
}

/**
 * Tính GPA trung bình c?a l?p
 * 
 * @param students M?ng ch?a danh sách sinh viên
 * @param count S? lu?ng sinh viên trong danh sách
 * @return GPA trung bình (float), tr? v? 0.0 n?u danh sách r?ng
 * 
 * Hàm này tính t?ng GPA c?a t?t c? sinh viên và chia cho s? lu?ng sinh viên.
 * N?u danh sách r?ng (count = 0), hàm tr? v? 0.0.
 */
float calculateAverageGPA(struct Student students[], int count) {
    if (count == 0) {
        return 0.0;
    }
    
    float sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += students[i].gpa;
    }
    
    return sum / count;
}

int main() {
    struct Student students[100];
    int count = 0;
    float avgGPA;
    
    // T?o 10 sinh viên gi? l?p v?i GPA khác nhau
    printf("=== TAO 10 SINH VIEN GIA LAP ===\n");
    
    students[0].id = 1;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 8.5;
    
    students[1].id = 2;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 19;
    students[1].gpa = 7.8;
    
    students[2].id = 3;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 21;
    students[2].gpa = 9.2;
    
    students[3].id = 4;
    strcpy(students[3].name, "Pham Thi D");
    students[3].age = 20;
    students[3].gpa = 8.0;
    
    students[4].id = 5;
    strcpy(students[4].name, "Hoang Van E");
    students[4].age = 22;
    students[4].gpa = 7.5;
    
    students[5].id = 6;
    strcpy(students[5].name, "Vu Thi F");
    students[5].age = 19;
    students[5].gpa = 9.0;
    
    students[6].id = 7;
    strcpy(students[6].name, "Dao Van G");
    students[6].age = 21;
    students[6].gpa = 8.3;
    
    students[7].id = 8;
    strcpy(students[7].name, "Bui Thi H");
    students[7].age = 20;
    students[7].gpa = 7.2;
    
    students[8].id = 9;
    strcpy(students[8].name, "Dinh Van I");
    students[8].age = 22;
    students[8].gpa = 8.7;
    
    students[9].id = 10;
    strcpy(students[9].name, "Ngo Thi K");
    students[9].age = 19;
    students[9].gpa = 9.5;
    
    count = 10;
    
    // In danh sách sinh viên
    printStudents(students, count);
    
    // Tính và in GPA trung bình
    avgGPA = calculateAverageGPA(students, count);
    printf("GPA trung binh cua lop la: %.2f\n", avgGPA);
    
    // Test case: Danh sách r?ng
    printf("\n=== TEST CASE: DANH SACH RONG ===\n");
    struct Student emptyList[100];
    int emptyCount = 0;
    float emptyAvgGPA = calculateAverageGPA(emptyList, emptyCount);
    printf("GPA trung binh cua danh sach rong: %.2f\n", emptyAvgGPA);
    
    return 0;
}
