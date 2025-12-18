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

/**
 * Ð?c danh sách sinh viên t? file v?i tên file do ngu?i dùng ch? d?nh
 * 
 * @param filename Tên file c?n d?c (ví d?: "classA.txt", "classB.txt")
 * @param students M?ng d? luu danh sách sinh viên d?c du?c
 * @param maxCount S? lu?ng t?i da sinh viên có th? d?c
 * @return S? lu?ng sinh viên d?c du?c t? file, 0 n?u có l?i
 * 
 * QUY TRÌNH X? LÝ NHI?U FILE:
 * Bu?c 1: M? file v?i tên do ngu?i dùng nh?p
 *         - S? d?ng fopen() v?i mode "r" (read)
 *         - Ki?m tra file có t?n t?i và m? du?c không
 * Bu?c 2: Ð?c và b? qua dòng header (n?u có)
 *         - Dòng header thu?ng ch?a: "ID   Name   Age   GPA"
 *         - S? d?ng fgets() d? d?c m?t dòng
 * Bu?c 3: Ð?c t?ng dòng d? li?u sinh viên
 *         - S? d?ng vòng l?p while v?i fgets() d? d?c t?ng dòng
 *         - Parse d? li?u b?ng sscanf() d? tách các tru?ng
 *         - Ki?m tra s? lu?ng tru?ng d?c du?c (ph?i = 4)
 * Bu?c 4: Luu d? li?u vào m?ng students
 *         - Tang bi?n d?m count sau m?i l?n d?c thành công
 *         - Ki?m tra không vu?t quá maxCount
 * Bu?c 5: Ðóng file và tr? v? k?t qu?
 *         - S? d?ng fclose() d? gi?i phóng tài nguyên
 *         - Tr? v? s? lu?ng sinh viên d?c du?c
 */
int loadFromFileByName(const char *filename, struct Student students[], int maxCount) {
    // BU?C 1: M? file v?i tên do ngu?i dùng ch? d?nh
    // S? d?ng fopen() v?i mode "r" d? d?c file
    FILE *file = fopen(filename, "r");
    
    // Ki?m tra file có m? du?c không
    // N?u file không t?n t?i ho?c không có quy?n d?c, fopen() tr? v? NULL
    if (file == NULL) {
        printf("Khong the mo file '%s' de doc!\n", filename);
        printf("Kiem tra lai ten file hoac duong dan file.\n");
        return 0; // Tr? v? 0 n?u không d?c du?c
    }
    
    // BU?C 2: Ð?c và b? qua dòng header
    // Dòng header thu?ng có d?nh d?ng: "ID   Name   Age   GPA"
    char line[200]; // Buffer d? luu t?ng dòng d?c du?c
    int count = 0;  // Bi?n d?m s? lu?ng sinh viên d?c du?c
    
    // Ð?c dòng d?u tiên (header) nhung không x? lý
    if (fgets(line, sizeof(line), file) != NULL) {
        // Dòng header dã du?c d?c và b? qua
        // Ti?p t?c d?c các dòng d? li?u bên du?i
    }
    
    // BU?C 3: Ð?c t?ng dòng d? li?u sinh viên
    // Vòng l?p while s? ti?p t?c cho d?n khi:
    // - Ð?c h?t file (fgets() tr? v? NULL)
    // - Ho?c d?t s? lu?ng t?i da (count >= maxCount)
    while (count < maxCount && fgets(line, sizeof(line), file) != NULL) {
        // BU?C 4: Parse d? li?u t? dòng v?a d?c
        // Vì tên có th? có kho?ng tr?ng, c?n x? lý d?c bi?t
        // Ð?nh d?ng file: "ID   Name(có th? có kho?ng tr?ng)   Age   GPA"
        // Cách d?c: Ð?c ID d?u tiên, sau dó d?c GPA và Age t? cu?i dòng lên,
        // ph?n còn l?i ? gi?a chính là tên
        
        int id, age;
        float gpa;
        char name[50];
        
        // Lo?i b? ký t? xu?ng dòng ? cu?i
        char *newline = strchr(line, '\n');
        if (newline) *newline = '\0';
        newline = strchr(line, '\r');
        if (newline) *newline = '\0';
        
        // B? qua dòng tr?ng
        if (strlen(line) == 0) continue;
        
        // Ð?c ID t? d?u dòng
        char *ptr = line;
        // B? qua kho?ng tr?ng d?u dòng
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        
        // Ð?c ID
        if (sscanf(ptr, "%d", &id) != 1) continue;
        
        // Tìm v? trí k?t thúc ID (sau s? và kho?ng tr?ng)
        while (*ptr >= '0' && *ptr <= '9') ptr++;
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        
        // Tìm v? trí cu?i cùng c?a dòng
        char *end = line + strlen(line) - 1;
        
        // Tìm v? trí b?t d?u c?a GPA (s? th?p phân cu?i cùng)
        char *gpaStart = end;
        while (gpaStart > ptr && ((*gpaStart >= '0' && *gpaStart <= '9') || *gpaStart == '.')) {
            gpaStart--;
        }
        gpaStart++; // B?t d?u t? ký t? s? d?u tiên c?a GPA
        
        // Ð?c GPA
        if (sscanf(gpaStart, "%f", &gpa) != 1) continue;
        
        // Tìm v? trí b?t d?u c?a Age (s? nguyên tru?c GPA)
        // Tìm kho?ng tr?ng tru?c GPA
        char *beforeGPA = gpaStart - 1;
        while (beforeGPA > ptr && (*beforeGPA == ' ' || *beforeGPA == '\t')) beforeGPA--;
        
        // Tìm d?u s? nguyên Age
        char *ageStart = beforeGPA;
        while (ageStart > ptr && (*ageStart >= '0' && *ageStart <= '9')) ageStart--;
        ageStart++; // B?t d?u t? ký t? s? d?u tiên c?a Age
        
        // Ð?c Age
        if (sscanf(ageStart, "%d", &age) != 1) continue;
        
        // Tên là ph?n còn l?i gi?a ID và Age
        char *nameStart = ptr;
        char *nameEnd = ageStart - 1;
        // Lo?i b? kho?ng tr?ng ? cu?i tên
        while (nameEnd > nameStart && (*nameEnd == ' ' || *nameEnd == '\t')) nameEnd--;
        nameEnd++; // Ð? bao g?m ký t? cu?i cùng c?a tên
        
        // Copy tên vào buffer
        int nameLen = nameEnd - nameStart;
        if (nameLen > 0 && nameLen < 50) {
            strncpy(name, nameStart, nameLen);
            name[nameLen] = '\0';
            
            // Lo?i b? kho?ng tr?ng th?a ? d?u tên
            char *trimmed = name;
            while (*trimmed == ' ' || *trimmed == '\t') trimmed++;
            if (trimmed != name) {
                memmove(name, trimmed, strlen(trimmed) + 1);
            }
            
            // Luu vào m?ng
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }
    
    // BU?C 5: Ðóng file và tr? v? k?t qu?
    // Luôn nh? dóng file sau khi s? d?ng d? gi?i phóng tài nguyên
    fclose(file);
    
    // Tr? v? s? lu?ng sinh viên d?c du?c
    return count;
}

/**
 * Luu danh sách sinh viên vào file v?i tên file ch? d?nh
 * 
 * @param filename Tên file c?n ghi (ví d?: "classA.txt", "classB.txt")
 * @param students M?ng ch?a danh sách sinh viên c?n ghi
 * @param count S? lu?ng sinh viên trong danh sách
 * 
 * QUY TRÌNH GHI NHI?U FILE:
 * Bu?c 1: M? file v?i mode "w" (write) - s? t?o m?i ho?c ghi dè file cu
 * Bu?c 2: Ghi dòng header vào file
 * Bu?c 3: Ghi t?ng sinh viên vào file v?i d?nh d?ng chu?n
 * Bu?c 4: Ðóng file và thông báo k?t qu?
 */
void saveToFileByName(const char *filename, struct Student students[], int count) {
    // BU?C 1: M? file v?i mode "w" d? ghi
    // Mode "w" s? t?o file m?i n?u chua t?n t?i, ho?c ghi dè n?u dã t?n t?i
    FILE *file = fopen(filename, "w");
    
    // Ki?m tra file có m? du?c không
    if (file == NULL) {
        printf("Khong the mo file '%s' de ghi!\n", filename);
        return;
    }
    
    // BU?C 2: Ghi dòng header vào file
    // Header giúp ngu?i d?c hi?u c?u trúc d? li?u
    fprintf(file, "ID   Name   Age   GPA\n");
    
    // BU?C 3: Ghi t?ng sinh viên vào file
    // S? d?ng vòng l?p for d? duy?t qua t?t c? sinh viên
    for (int i = 0; i < count; i++) {
        // Ghi m?i sinh viên v?i d?nh d?ng: id name age gpa
        // S? d?ng fprintf() d? ghi có d?nh d?ng
        fprintf(file, "%-4d %-6s %-4d %.1f\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    // BU?C 4: Ðóng file và thông báo
    fclose(file);
    printf("Da luu %d sinh vien vao file '%s'\n", count, filename);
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
 * Thêm sinh viên m?i vào danh sách
 * 
 * @param students M?ng ch?a danh sách sinh viên
 * @param count Con tr? d?n bi?n d?m s? lu?ng sinh viên (s? du?c c?p nh?t)
 * @param maxCount S? lu?ng t?i da sinh viên có th? luu
 * @param newStudent Sinh viên m?i c?n thêm
 * @return 1 n?u thêm thành công, 0 n?u th?t b?i (trùng ID ho?c danh sách d?y)
 * 
 * Hàm này s? ki?m tra:
 * - ID có trùng v?i sinh viên nào trong danh sách không
 * - Danh sách còn ch? tr?ng không
 * N?u h?p l?, thêm sinh viên vào cu?i danh sách và tang count.
 */
int addStudent(struct Student students[], int *count, int maxCount, struct Student newStudent) {
    // Ki?m tra danh sách dã d?y chua
    if (*count >= maxCount) {
        printf("Danh sach da day! Khong the them sinh vien moi.\n");
        return 0;
    }
    
    // Ki?m tra ID có trùng không
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("ID %d da ton tai! Khong the them sinh vien trung ID.\n", newStudent.id);
            return 0;
        }
    }
    
    // Thêm sinh viên vào cu?i danh sách
    students[*count] = newStudent;
    (*count)++;
    
    printf("Da them sinh vien: ID=%d, Name=%s, Age=%d, GPA=%.1f\n", 
           newStudent.id, newStudent.name, newStudent.age, newStudent.gpa);
    return 1;
}

/**
 * Xóa sinh viên theo ID kh?i danh sách
 * 
 * @param students M?ng ch?a danh sách sinh viên
 * @param count Con tr? d?n bi?n d?m s? lu?ng sinh viên (s? du?c c?p nh?t)
 * @param id ID c?a sinh viên c?n xóa
 * @return 1 n?u xóa thành công, 0 n?u không tìm th?y sinh viên
 * 
 * Hàm này s?:
 * - Tìm sinh viên có ID trùng kh?p
 * - N?u tìm th?y, xóa b?ng cách d?ch chuy?n các ph?n t? phía sau lên
 * - Gi?m count di 1
 */
int deleteStudentByID(struct Student students[], int *count, int id) {
    // Tìm v? trí sinh viên c?n xóa
    int foundIndex = -1;
    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            foundIndex = i;
            break;
        }
    }
    
    // Ki?m tra có tìm th?y không
    if (foundIndex == -1) {
        printf("Khong tim thay sinh vien co ID=%d de xoa!\n", id);
        return 0;
    }
    
    // D?ch chuy?n các ph?n t? phía sau lên d? xóa
    // Ví d?: [1, 2, 3, 4] xóa 2 -> [1, 3, 4, 4]
    // Sau dó gi?m count d? b? qua ph?n t? cu?i
    for (int i = foundIndex; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }
    
    // Gi?m s? lu?ng sinh viên
    (*count)--;
    
    printf("Da xoa sinh vien co ID=%d\n", id);
    return 1;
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
    int count = 0;
    struct Student newStudent;
    int deleteID;
    char inputLine[200];
    
    // Kh?i t?o danh sách ban d?u v?i 3 sinh viên
    printf("=== KHOI TAO DANH SACH BAN DAU ===\n");
    students[0].id = 1; strcpy(students[0].name, "An"); students[0].age = 20; students[0].gpa = 8.0;
    students[1].id = 2; strcpy(students[1].name, "Binh"); students[1].age = 21; students[1].gpa = 7.5;
    students[2].id = 3; strcpy(students[2].name, "Chi"); students[2].age = 19; students[2].gpa = 9.0;
    count = 3;
    
    printf("Danh sach ban dau:\n");
    printStudentsSimple(students, count);
    
    // ============================================================
    // PH?N 1: THÊM SINH VIÊN M?I
    // ============================================================
    printf("\n=== THEM SINH VIEN MOI ===\n");
    printf("Nhap: Them <ID> <Ten> <Tuoi> <GPA>\n");
    printf("Vi du: Them 4 Dung 22 6.5\n");
    printf("Nhap: ");
    
    char inputLine[200];
    // Ð?c c? dòng d? x? lý d?nh d?ng "Thêm: 4 Dung 22 6.5"
    fgets(inputLine, sizeof(inputLine), stdin);
    // Lo?i b? ký t? xu?ng dòng
    inputLine[strcspn(inputLine, "\n")] = 0;
    
    // Parse dòng input
    if (strstr(inputLine, "Them") != NULL || strstr(inputLine, "Thêm") != NULL) {
        // Tìm v? trí b?t d?u c?a s? (sau "Thêm" ho?c "Thêm:")
        char *ptr = inputLine;
        while (*ptr && (*ptr < '0' || *ptr > '9')) ptr++;
        
        if (*ptr) {
            // Ð?c ID, tên, tu?i, GPA
            if (sscanf(ptr, "%d %s %d %f", &newStudent.id, newStudent.name, &newStudent.age, &newStudent.gpa) == 4) {
                addStudent(students, &count, 100, newStudent);
            }
        }
    }
    
    // ============================================================
    // PH?N 2: XÓA SINH VIÊN THEO ID
    // ============================================================
    printf("\n=== XOA SINH VIEN THEO ID ===\n");
    printf("Nhap: Xoa <ID>\n");
    printf("Vi du: Xoa 2\n");
    printf("Nhap: ");
    
    // Ð?c c? dòng d? x? lý d?nh d?ng "Xóa: 2"
    fgets(inputLine, sizeof(inputLine), stdin);
    // Lo?i b? ký t? xu?ng dòng
    inputLine[strcspn(inputLine, "\n")] = 0;
    
    // Parse dòng input
    if (strstr(inputLine, "Xoa") != NULL || strstr(inputLine, "Xóa") != NULL) {
        // Tìm v? trí b?t d?u c?a s? (sau "Xóa" ho?c "Xóa:")
        char *ptr = inputLine;
        while (*ptr && (*ptr < '0' || *ptr > '9')) ptr++;
        
        if (*ptr) {
            // Ð?c ID
            if (sscanf(ptr, "%d", &deleteID) == 1) {
                deleteStudentByID(students, &count, deleteID);
            }
        }
    }
    
    // ============================================================
    // PH?N 3: HI?N TH? DANH SÁCH SAU KHI CH?NH S?A
    // ============================================================
    printf("\n=== DANH SACH SAU KHI CHINH SUA ===\n");
    printStudentsSimple(students, count);
    
    // ============================================================
    // PH?N 4: TEST CASE - THÊM TRÙNG ID
    // ============================================================
    printf("\n=== TEST CASE 1: THEM TRUNG ID ===\n");
    struct Student duplicateStudent;
    duplicateStudent.id = 1; // ID dã t?n t?i
    strcpy(duplicateStudent.name, "Test");
    duplicateStudent.age = 25;
    duplicateStudent.gpa = 5.0;
    addStudent(students, &count, 100, duplicateStudent);
    
    // ============================================================
    // PH?N 5: TEST CASE - XÓA KHÔNG T?N T?I
    // ============================================================
    printf("\n=== TEST CASE 2: XOA KHONG TON TAI ===\n");
    deleteStudentByID(students, &count, 999); // ID không t?n t?i
    
    return 0;
}
