#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

void printHeader() {
    printf("+------+------------------------------+------+-------+\n");
    printf("|  ID  |            Ten               | Tuoi |  GPA  |\n");
    printf("+------+------------------------------+------+-------+\n");
}

void printStudent(struct Student *student) {
    printf("| %-4d | %-28s | %-4d | %-5.2f |\n", 
           student->id, student->name, student->age, student->gpa);
}

void printFooter() {
    printf("+------+------------------------------+------+-------+\n");
}

void printAllStudents(struct Student students[], int size) {
    if (size == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    
    printf("\n========== DANH SACH SINH VIEN ==========\n\n");
    printHeader();
    
    for (int i = 0; i < size; i++) {
        printStudent(&students[i]);
    }
    
    printFooter();
    printf("\nTong so sinh vien: %d\n\n", size);
}

int addStudent(struct Student students[], int *size, int maxSize, int id, const char *name, int age, float gpa) {
    if (*size >= maxSize) {
        printf("[Loi] Danh sach da day! Khong the them sinh vien moi.\n");
        return 0;
    }
    
    for (int i = 0; i < *size; i++) {
        if (students[i].id == id) {
            printf("[Loi] ID %d da ton tai! Khong the them sinh vien trung ID.\n", id);
            return 0;
        }
    }
    
    students[*size].id = id;
    strcpy(students[*size].name, name);
    students[*size].age = age;
    students[*size].gpa = gpa;
    
    (*size)++;
    
    printf("[Thanh cong] Da them sinh vien: ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n", id, name, age, gpa);
    return 1;
}

int deleteStudentById(struct Student students[], int *size, int deleteId) {
    if (*size == 0) {
        printf("[Loi] Danh sach rong! Khong co sinh vien nao de xoa.\n");
        return 0;
    }
    
    int foundIndex = -1;
    for (int i = 0; i < *size; i++) {
        if (students[i].id == deleteId) {
            foundIndex = i;
            break;
        }
    }
    
    if (foundIndex == -1) {
        printf("[Loi] Khong tim thay sinh vien co ID %d! Khong the xoa.\n", deleteId);
        return 0;
    }
    
    int deletedId = students[foundIndex].id;
    char deletedName[50];
    strcpy(deletedName, students[foundIndex].name);

    for (int i = foundIndex; i < *size - 1; i++) {
        students[i] = students[i + 1];
    }
  
    (*size)--;
    
    printf("[Thanh cong] Da xoa sinh viên: ID=%d, Ten=%s\n", deletedId, deletedName);
    return 1;
}

int main() {

    const int MAX_STUDENTS = 10;
    struct Student students[MAX_STUDENTS];
    int size = 0;  
    
    printf("========== KHOI TAO DANH SACH BAN DAU ==========\n");
    
    addStudent(students, &size, MAX_STUDENTS, 1, "An", 20, 8.0);
    addStudent(students, &size, MAX_STUDENTS, 2, "Binh", 21, 7.5);
    addStudent(students, &size, MAX_STUDENTS, 3, "Chi", 19, 9.0);
    
    printf("\n");
    printAllStudents(students, size);
    
    printf("==========================================\n");
    printf("    TEST CASE: THEM VA XOA SINH VIEN\n");
    printf("==========================================\n");
    
    printf("\n--- Test Case 1: Them sinh vien moi (ID hop le) ---\n");
    printf("Them: 4 Dung 22 6.5\n");
    int result1 = addStudent(students, &size, MAX_STUDENTS, 4, "Dung", 22, 6.5);
    if (result1 == 1) {
        printf("-> Ket qua: Them thanh cong!\n");
    } else {
        printf("-> Ket qua: Them that bai!\n");
    }
    
    printf("\n--- Test Case 2: Them sinh vien trung ID (ID da ton tai) ---\n");
    printf("Them: 1 Nam 23 8.5 (ID 1 da ton tai)\n");
    int result2 = addStudent(students, &size, MAX_STUDENTS, 1, "Nam", 23, 8.5);
    if (result2 == 1) {
        printf("-> Ket qua: Them thanh cong!\n");
    } else {
        printf("-> Ket qua: Them that bai! (ID da ton tai - dung nhu mong doi)\n");
    }
    
    printf("\n--- Test Case 3: Xoa sinh vien theo ID (ID ton tai) ---\n");
    printf("Xoa: 2\n");
    int result3 = deleteStudentById(students, &size, 2);
    if (result3 == 1) {
        printf("-> Ket qua: Xoa thanh cong!\n");
    } else {
        printf("-> Ket qua: Xoa that bai!\n");
    }
    
    printf("\n--- Test Case 4: Xoa sinh vien khong ton tai (ID khong ton tai) ---\n");
    printf("Xoa: 999 (ID khong ton tai)\n");
    int result4 = deleteStudentById(students, &size, 999);
    if (result4 == 1) {
        printf("-> Ket qua: Xoa thanh cong!\n");
    } else {
        printf("-> Ket qua: Xoa that bai! (Khong tim thay ID - dung nhu mong doi)\n");
    }
    
    printf("\n--- Test Case 5: Them sinh vien trung ID khac ---\n");
    printf("Them: 3 Em 24 7.0 (ID 3 da ton tai)\n");
    int result5 = addStudent(students, &size, MAX_STUDENTS, 3, "Em", 24, 7.0);
    if (result5 == 1) {
        printf("-> Ket qua: Them thanh cong!\n");
    } else {
        printf("-> Ket qua: Them that bai! (ID da ton tai - dung nhu mong doi)\n");
    }
    
    printf("\n");
    printf("==========================================\n");
    printf("    DANH SACH SAU KHI CHINH SUA\n");
    printf("==========================================\n");
    printAllStudents(students, size);
    
    printf("Danh sach sau khi chinh sua:\n");
    for (int i = 0; i < size; i++) {
        printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    
    printf("\n==========================================\n");
    printf("         KET THUC TEST CASE\n");
    printf("==========================================\n\n");
    
    return 0;
}

