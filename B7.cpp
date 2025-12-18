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

/**
 * S?p x?p danh sách sinh viên theo GPA gi?m d?n (t? cao xu?ng th?p)
 * S? d?ng thu?t toán Bubble Sort
 * 
 * @param students M?ng ch?a danh sách sinh viên
 * @param count S? lu?ng sinh viên trong danh sách
 * 
 * LOGIC THU?T TOÁN BUBBLE SORT:
 * 1. So sánh t?ng c?p ph?n t? li?n k? (students[i] và students[i+1])
 * 2. N?u ph?n t? tru?c có GPA nh? hon ph?n t? sau, d?i ch? chúng
 * 3. L?p l?i quá trình này cho d?n khi không còn c?p nào c?n d?i ch?
 * 4. Sau m?i vòng l?p ngoài, ph?n t? có GPA nh? nh?t s? "n?i" lên cu?i danh sách
 * 
 * Ð? ph?c t?p: O(n²) trong tru?ng h?p x?u nh?t
 * - Vòng l?p ngoài: n-1 l?n
 * - Vòng l?p trong: n-1, n-2, ..., 1 l?n
 * 
 * Uu di?m: D? hi?u, d? implement, ?n d?nh (stable sort)
 * Nhu?c di?m: Ch?m v?i danh sách l?n
 */
void sortByGPA(struct Student students[], int count) {
    int i, j;
    struct Student temp;
    
    // Vòng l?p ngoài: s? l?n duy?t qua danh sách
    for (i = 0; i < count - 1; i++) {
        // Vòng l?p trong: so sánh các c?p ph?n t? li?n k?
        for (j = 0; j < count - 1 - i; j++) {
            // So sánh GPA: n?u ph?n t? tru?c nh? hon ph?n t? sau, d?i ch?
            // S?p x?p gi?m d?n: ph?n t? có GPA cao hon s? ? tru?c
            if (students[j].gpa < students[j + 1].gpa) {
                // Ð?i ch? hai ph?n t?
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

int main() {
    struct Student students[100];
    int count;
    
    // TEST CASE 1: GPA b?ng nhau
    printf("=== TEST CASE 1: GPA BANG NHAU ===\n");
    struct Student test1[3];
    test1[0].id = 1;
    strcpy(test1[0].name, "An");
    test1[0].age = 20;
    test1[0].gpa = 8.0;
    
    test1[1].id = 2;
    strcpy(test1[1].name, "Binh");
    test1[1].age = 21;
    test1[1].gpa = 8.0;
    
    test1[2].id = 3;
    strcpy(test1[2].name, "Chi");
    test1[2].age = 19;
    test1[2].gpa = 8.0;
    
    printf("Danh sach truoc khi sap xep:\n");
    printStudentsSimple(test1, 3);
    
    sortByGPA(test1, 3);
    printf("Danh sach sau khi sap xep:\n");
    printStudentsSimple(test1, 3);
    
    // TEST CASE 2: GPA tang d?n s?n (c?n s?p x?p gi?m d?n)
    printf("\n=== TEST CASE 2: GPA TANG DAN SAN ===\n");
    struct Student test2[3];
    test2[0].id = 1;
    strcpy(test2[0].name, "An");
    test2[0].age = 20;
    test2[0].gpa = 7.5;
    
    test2[1].id = 2;
    strcpy(test2[1].name, "Binh");
    test2[1].age = 21;
    test2[1].gpa = 8.0;
    
    test2[2].id = 3;
    strcpy(test2[2].name, "Chi");
    test2[2].age = 19;
    test2[2].gpa = 9.0;
    
    printf("Danh sach truoc khi sap xep (tang dan):\n");
    printStudentsSimple(test2, 3);
    
    sortByGPA(test2, 3);
    printf("Danh sach sau khi sap xep:\n");
    printStudentsSimple(test2, 3);
    
    // TEST CASE 3: GPA ng?u nhiên
    printf("\n=== TEST CASE 3: GPA NGAU NHIEN ===\n");
    struct Student test3[3];
    test3[0].id = 1;
    strcpy(test3[0].name, "An");
    test3[0].age = 20;
    test3[0].gpa = 8.0;
    
    test3[1].id = 2;
    strcpy(test3[1].name, "Binh");
    test3[1].age = 21;
    test3[1].gpa = 7.5;
    
    test3[2].id = 3;
    strcpy(test3[2].name, "Chi");
    test3[2].age = 19;
    test3[2].gpa = 9.0;
    
    printf("Danh sach truoc khi sap xep (ngau nhien):\n");
    printStudentsSimple(test3, 3);
    
    sortByGPA(test3, 3);
    printf("Danh sach sau khi sap xep:\n");
    printStudentsSimple(test3, 3);
    
    return 0;
}
