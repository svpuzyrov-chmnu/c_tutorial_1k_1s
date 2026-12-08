#include "student.h"
#include <string.h>
#include <stdio.h>

#ifdef __linux__
int stricmp(char const *s1, char const *s2) {
	return strcasecmp(s1, s2);
}
#endif

void print_student(PSTUDENT student)
{
	if (student == NULL)
	{
		printf("Student is NULL\n");
		return;
	}

	printf("Name: %s\n", student->name);
	printf("Student ID: %s\n", student->student_id);
	printf("Age: %d\n", student->age);
	printf("Average Score: %.2f\n", student->avg_score);
	printf("Group ID: %d\n", student->group_id);
	printf("Gender: %c\n", student->gender);
}

void print_students(PSTUDENT students, int size)
{
	if (!students)
	{
		printf("Students array is NULL\n");
		return;
	}

	for (int i = 0; i < size; ++i)
	{
		printf("#%d:\n", i + 1);
		print_student(&students[i]);
	}
}

int search_student_by_name(struct Student* students, int size, char* name)
{
	if (!students || !name)
	{
		return -1; // Invalid input
	}

	for (int i = 0; i < size; ++i)
	{
		if (stricmp(students[i].name, name) == 0)
		{
			return i; // Found the student, return the index
		}
	}
	return -1; // Student not found
}

int find_first_student_by_name(struct Student* students, int size, char* name)
{
	if (!students || !name)
	{
		return -1; // Invalid input
	}
	for (int i = 0; i < size; ++i)
	{
		if (strstr(students[i].name, name))
		{
			return i; // Found the first student with the given name, return the index
		}
	}
	return -1; // Student not found
}