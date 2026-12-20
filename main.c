#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#define CRITICAL 1 
#define MODERATE 2 
#define LOW 
3 
typedef struct Patient { 
int id; 
char name[50]; 
int priority; 
struct Patient *next; 
} Patient; 
Patient *head = NULL; 
/* 1 = CRITICAL, 2 = MODERATE, 3 = LOW */ 
/* list is always sorted by priority */ 
const char *levelName(int p) { 
switch (p) { 
case CRITICAL: return "CRITICAL"; 
case MODERATE: return "MODERATE"; 
default: 
return "LOW"; 
} 
} 
int readLevel(void) { 
int c; 
printf("Emergency level (1-CRITICAL, 2-MODERATE, 3-LOW): "); 
while (scanf("%d", &c) != 1 || c < 1 || c > 3) { 
while (getchar() != '\n'); 
printf("Invalid. Enter 1, 2 or 3: "); 
} 
return c; 
} 
/* Insert node in sorted position (stable: after existing same-priority patients) */ 
void insertSorted(Patient *n) { 
if (head == NULL || n->priority < head->priority) { 
n->next = head; 
head = n; 
return; 
} 
Patient *cur = head; 
while (cur->next != NULL && cur->next->priority <= n->priority) 
cur = cur->next; 
n->next = cur->next;
cur->next = n; 
} 
Patient *findById(int id) { 
for (Patient *p = head; p != NULL; p = p->next) 
if (p->id == id) return p; 
return NULL; 
} 
/* Remove node from list WITHOUT freeing it */ 
Patient *unlink_node(int id) { 
Patient *cur = head, *prev = NULL; 
while (cur != NULL && cur->id != id) { 
prev = cur; 
cur = cur->next; 
} 
if (cur == NULL) return NULL; 
if (prev == NULL) head = cur->next; 
else prev->next = cur->next; 
cur->next = NULL; 
return cur; 
} 
void registerPatient(void) { 
int id; 
printf("Enter Patient ID: "); 
scanf("%d", &id); 
if (findById(id)) { 
printf("A patient with this ID already exists.\n"); 
return; 
} 
Patient *n = (Patient *)malloc(sizeof(Patient)); 
if (n == NULL) { 
printf("Memory allocation failed!\n"); 
return; 
} 
n->id = id; 
printf("Enter Name: "); 
scanf(" %49[^\n]", n->name); 
n->priority = readLevel(); 
n->next = NULL; 
insertSorted(n); 
printf("Patient registered successfully.\n"); 
} 
void searchPatient(void) { 
int id; 
printf("Enter Patient ID: "); 
scanf("%d", &id); 
Patient *p = findById(id); 
if (!p) { printf("Patient not found.\n"); return; } 
printf("\nPatient ID: %d\nName: %s\nEmergency: %s\nPriority: %d\n", 
p->id, p->name, levelName(p->priority), p->priority); 
} 
void displayAll(void) { 
if (!head) { printf("No patients registered.\n"); return; } 
printf("\n%-8s %-20s %-10s\n", "ID", "Name", "Emergency"); 
printf(" ------------------------------------- \n"); 
for (Patient *p = head; p; p = p->next) 
printf("%-8d %-20s %-10s\n", p->id, p->name, levelName(p->priority)); 
} 
void displayPriorityList(void) { 
if (!head) { printf("No patients registered.\n"); return; } 
printf("\n===== EMERGENCY PRIORITY LIST =====\n"); 
for (Patient *p = head; p; p = p->next) { 
printf("\nPatient ID: %d\nName: %s\nEmergency: %s\nPriority: %d\n", 
p->id, p->name, levelName(p->priority), p->priority); 
} 
} 
void updatePatient(void) { 
int id; 
printf("Enter Patient ID to update: "); 
scanf("%d", &id); 
Patient *n = unlink_node(id); 
/* take out, edit, re-insert so order stays correct */ 
if (!n) { printf("Patient not found.\n"); return; } 
printf("Enter new Name: "); 
scanf(" %49[^\n]", n->name); 
n->priority = readLevel(); 
insertSorted(n); 
printf("Patient updated successfully.\n"); 
} 
void dischargePatient(void) { 
int id; 
printf("Enter Patient ID to discharge: "); 
scanf("%d", &id); 
Patient *n = unlink_node(id); 
if (!n) { printf("Patient not found.\n"); return; } 
printf("Patient %s discharged.\n", n->name); 
free(n); 
} 
/* release memory */ 
void freeAll(void) {
  while (head) { 
Patient *t = head; 
head = head->next; 
free(t); 
} 
} 
 
int main(void) { 
int choice; 
do { 
printf("\n===== EMERGENCY PATIENT MANAGEMENT =====\n\n"); 
printf("1. Register Patient\n2. Search Patient by ID\n3. Display All Patients\n"); 
printf("4. Display Emergency-Wise Priority List\n5. Update Patient Details\n"); 
printf("6. Discharge Patient\n7. Exit\n\nEnter choice: "); 
if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); choice = 0; } 
switch (choice) { 
case 1: registerPatient(); 
case 2: searchPatient(); 
case 3: displayAll(); 
break; 
break; 
break; 
case 4: displayPriorityList(); break; 
case 5: updatePatient(); break; 
case 6: dischargePatient(); break; 
case 7: freeAll(); printf("All memory freed. Goodbye!\n"); break; 
default: printf("Invalid choice.\n"); 
} 
} while (choice != 7); 
return 0; 
} 
