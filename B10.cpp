#include <stdio.h>
#include <string.h>

#define MAX 100

// ==============================
// Khai báo cấu trúc sinh viên
// ==============================
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

Student students[MAX]; // Mảng lưu sinh viên
int count = 0;         // Số lượng sinh viên hiện tại

// ==============================
// Sinh 10 sinh viên giả lập
// ==============================
void generateFakeStudents() {
    count = 10;
    students[0] = (Student){1, "Nguyen Van A", 20, 3.2};
    students[1] = (Student){2, "Tran Thi B", 21, 3.6};
    students[2] = (Student){3, "Le Van C", 19, 2.9};
    students[3] = (Student){4, "Pham Thi D", 22, 3.8};
    students[4] = (Student){5, "Hoang Van E", 20, 3.1};
    students[5] = (Student){6, "Vo Thi F", 21, 3.4};
    students[6] = (Student){7, "Dang Van G", 23, 2.7};
    students[7] = (Student){8, "Bui Thi H", 19, 3.9};
    students[8] = (Student){9, "Do Van I", 22, 3.0};
    students[9] = (Student){10, "Ngo Thi K", 20, 3.5};
}

// ==============================
// Chức năng 1 & 7: Nhập / Thêm sinh viên
// ==============================
void inputStudent() {
    if (count >= MAX) {
        printf("Danh sách đã đầy!\n");
        return;
    }

    Student s;
    printf("Nhập ID: ");
    scanf("%d", &s.id);
    getchar();

    printf("Nhập tên: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Nhập tuổi: ");
    scanf("%d", &s.age);

    printf("Nhập GPA: ");
    scanf("%f", &s.gpa);

    students[count++] = s;
    printf("Đã thêm sinh viên thành công!\n");
}

// ==============================
// Chức năng 2: In danh sách
// ==============================
void printStudents() {
    if (count == 0) {
        printf("Danh sách sinh viên rỗng\n");
        return;
    }

    printf("\n--- DANH SÁCH SINH VIÊN ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Tên: %s | Tuổi: %d | GPA: %.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
}

// ==============================
// Chức năng 3: Ghi file
// ==============================
void writeFile() {
    FILE *f = fopen("students.txt", "w");
    if (f == NULL) {
        printf("Không thể mở file!\n");
        return;
    }

    fprintf(f, "%d\n", count);
    for (int i = 0; i < count; i++) {
        fprintf(f, "%d;%s;%d;%.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fclose(f);
    printf("Đã ghi dữ liệu ra file students.txt\n");
}

// ==============================
// Chức năng 4: Đọc file
// ==============================
void readFile() {
    FILE *f = fopen("students.txt", "r");
    if (f == NULL) {
        printf("Chưa tồn tại file students.txt\n");
        return;
    }

    fscanf(f, "%d\n", &count);
    for (int i = 0; i < count; i++) {
        fscanf(f, "%d;%[^;];%d;%f\n",
               &students[i].id,
               students[i].name,
               &students[i].age,
               &students[i].gpa);
    }

    fclose(f);
    printf("Đã đọc dữ liệu từ file\n");
}

// ==============================
// Chức năng 5: Tìm kiếm theo tên
// ==============================
void searchStudent() {
    char key[50];
    int found = 0;

    getchar();
    printf("Nhập tên cần tìm: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    for (int i = 0; i < count; i++) {
        if (strstr(students[i].name, key) != NULL) {
            printf("ID: %d | Tên: %s | Tuổi: %d | GPA: %.2f\n",
                   students[i].id,
                   students[i].name,
                   students[i].age,
                   students[i].gpa);
            found = 1;
        }
    }

    if (!found)
        printf("Không tìm thấy sinh viên\n");
}

// ==============================
// Chức năng 6: Sắp xếp theo GPA
// ==============================
void sortStudents() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (students[i].gpa > students[j].gpa) {
                Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
    printf("Đã sắp xếp sinh viên theo GPA tăng dần\n");
}

// ==============================
// Chức năng 8: Xóa sinh viên
// ==============================
void deleteStudent() {
    int id;
    printf("Nhập ID cần xóa: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }
            count--;
            printf("Đã xóa sinh viên\n");
            return;
        }
    }

    printf("Không tìm thấy sinh viên cần xóa\n");
}

// ==============================
// Menu chính (lặp cho đến khi
```
