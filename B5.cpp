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

int main() {
    struct Student students[100];
    int count;
    int searchID;
    struct Student *found;
    
    // Ð?c danh sách t? file
    count = loadFromFile(students, 100);
    
    // In danh sách d?c t? file
    printf("Danh sach doc tu file:\n");
    printStudentsSimple(students, count);
    
    // Nh?p ID c?n tìm
    printf("\nNhap ID can tim: ");
    scanf("%d", &searchID);
    
    // Tìm ki?m sinh viên
    found = searchStudentByID(students, count, searchID);
    
    // In k?t qu?
    printf("\nKet qua tim kiem:\n");
    if (found != NULL) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        if (searchID < 0) {
            printf("ID khong hop le (ID am)!\n");
        } else {
            printf("Khong tim thay sinh vien co ID: %d\n", searchID);
        }
    }
    
    // Test case 1: ID t?n t?i
    printf("\n=== TEST CASE 1: ID ton tai ===\n");
    found = searchStudentByID(students, count, 1);
    if (found != NULL) {
        printf("Tim thay: ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("Khong tim thay!\n");
    }
    
    // Test case 2: ID không t?n t?i
    printf("\n=== TEST CASE 2: ID khong ton tai ===\n");
    found = searchStudentByID(students, count, 999);
    if (found != NULL) {
        printf("Tim thay: ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("Khong tim thay sinh vien co ID: 999\n");
    }
    
    // Test case 3: ID âm
    printf("\n=== TEST CASE 3: ID am ===\n");
    found = searchStudentByID(students, count, -1);
    if (found != NULL) {
        printf("Tim thay: ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("ID khong hop le (ID am: -1)!\n");
    }
    
    return 0;
}
