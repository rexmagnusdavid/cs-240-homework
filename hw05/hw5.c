/* David Wang, hw5.c, CS 24000, Spring 2025
 */

#include "hw5.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

#define AVAILABLE ('A')
#define BUSY ('B')
#define NULL_CHAR ('\0')
#define DEC_TO_PER (100)
#define OFFSET_DAY (100)
#define OFFSET_HOUR (8)
#define TITLE_MAX (2)

/* Description
 * Validates a string to check for a null terminator.
 *
 * Parameters
 * - string: The string to be validated
 * - length: The maximum length of the string
 */

int validate_string(char *string, int length) {
  for (int i = 0; i < length; i++) {
    if (string[i] == NULL_CHAR) {
      return OK;
    }
  }
  return 0;
} /* validate_string() */

/* Description
 * Validates an employee struct to ensure no errors.
 *
 * Parameters
 * - employee: The employee to be validated
 */

int validate_employee(employee_t employee) {
  if (validate_string(employee.first_name, MAX_NAME_LEN) != OK) {
    return 0;
  }
  if (validate_string(employee.last_name, MAX_NAME_LEN) != OK) {
    return 0;
  }
  if (employee.id_number == FREE_OFFICE) {
    return OK;
  }
  if (employee.id_number < 0) {
    return 0;
  }
  if ((employee.title < 0) || (employee.title > TITLE_MAX)) {
    return 0;
  }
  if (employee.salary <= 0.0) {
    return 0;
  }
  for (int i = 0; i < N_DAYS; i++) {
    for (int j = 0; j < N_HOURS; j++) {
      if (employee.schedule[i][j] == AVAILABLE) {
        continue;
      }
      if (employee.schedule[i][j] == BUSY) {
        continue;
      }
      return 0;
    }
  }
  return OK;
} /* validate_employee() */

/* Description
 * Reads the Nth employee record (where N is the second argument) from the
 * file (the first argument).
 *
 * Parameters
 * - file: The file to be read (must be already opened)
 * - record: The Nth employee record to be read
 */

employee_t read_employee(FILE *file, int record) {
  assert(file != NULL);
  assert(record >= 0);

  employee_t employee = BAD_EMPLOYEE;

  rewind(file);
  fseek(file, 0, SEEK_END);
  if (record * sizeof(employee_t) > ftell(file)) {
    return BAD_EMPLOYEE;
  }
  if (fseek(file, record * sizeof(employee_t), SEEK_SET) != 0) {
    return BAD_EMPLOYEE;
  }
  if (fread(&employee, sizeof(employee_t), 1, file) != 1) {
    return BAD_EMPLOYEE;
  }

  return employee;
} /* read_employee() */

/* Description
 * Writes the given employee information to the specified (already open) file
 * at the Nth position in the file.
 *
 * Parameters
 * - file: The file to be written (must be already opened)
 * - employee: The employee to be written
 * - record: The Nth employee record to be written
 */

int write_employee(FILE *file, employee_t employee, int record) {
  assert(file != NULL);
  assert(validate_employee(employee) == OK);
  assert(record >= 0);

  rewind(file);
  fseek(file, 0, SEEK_END);
  if (record * sizeof(employee_t) > ftell(file)) {
    return WRITE_ERR;
  }
  if (fseek(file, record * sizeof(employee_t), SEEK_SET) != 0) {
    return WRITE_ERR;
  }
  if (fwrite(&employee, sizeof(employee_t), 1, file) != 1) {
    return WRITE_ERR;
  }

  return OK;
} /* write_employee() */

/* Description
 * Takes a given employee and searches the file for the first available office
 * (an employee struct where id_number is set to FREE_OFFICE), starting from
 * the 0th office (the beginning of the file).
 *
 * Parameters
 * - file: The file to be read and written (must be already opened)
 * - employee: The employee to be hired
 */

int hire_employee(FILE *file, employee_t employee) {
  assert(file != NULL);
  assert(validate_employee(employee) == OK);

  rewind(file);
  int record = 0;
  while (1) {
    employee_t office = BAD_EMPLOYEE;

    if (fread(&office, sizeof(employee_t), 1, file) != 1) {
      return NO_OFFICE;
    }

    if (office.id_number != FREE_OFFICE) {
      record++;
      continue;
    }

    if (fwrite(&employee, sizeof(employee_t), 1, file) != 1) {
      return WRITE_ERR;
    }
    break;
  }

  return record;
} /* hire_employee() */

/* Description
 * Locates the employee in the file whose id, first, and last names match that
 * of the input employee, and sets that employee’s id in the file to
 * FREE_OFFICE.
 *
 * Parameters
 * - file: The file to be read and written (must be already opened)
 * - employee: The employee to be fired
 */

int fire_employee(FILE *file, employee_t employee) {
  assert(file != NULL);
  assert(validate_employee(employee) == OK);

  rewind(file);
  int record = 0;
  while (1) {
    employee_t office = BAD_EMPLOYEE;

    if (fread(&office, sizeof(employee_t), 1, file) != 1) {
      return NO_EMPLOYEE;
    }

    if (office.id_number != employee.id_number) {
      record++;
      continue;
    }
    if (strcmp(office.first_name, employee.first_name) != 0) {
      record++;
      continue;
    }
    if (strcmp(office.last_name, employee.last_name) != 0) {
      record++;
      continue;
    }

    fseek(file, record * sizeof(employee_t), SEEK_SET);
    int free_office = FREE_OFFICE;
    if (fwrite(&free_office, sizeof(int), 1, file) != 1) {
      return WRITE_ERR;
    }
    break;
  }

  return record;
} /* fire_employee() */

/* Description
 * Finds the percentage of offices occupied by employees with a salary greater
 * than the value specified by the second input argument.
 *
 * Parameters
 * - file: The file to be read (must be already opened)
 * - salary: The lower bound of the range of salaries to search for
 */

float percent_occupancy(FILE *file, float salary) {
  assert(file != NULL);
  assert(salary >= 0);

  rewind(file);
  float paid_employees = 0.0;
  float total_employees = 0.0;
  while (1) {
    employee_t employee = BAD_EMPLOYEE;

    if (fread(&employee, sizeof(employee_t), 1, file) != 1) {
      break;
    }

    total_employees++;

    if (employee.id_number == FREE_OFFICE) {
      continue;
    }
    if (employee.salary <= salary) {
      continue;
    }
    paid_employees++;
  }

  return paid_employees / total_employees * DEC_TO_PER;
} /* percent_occupancy() */

/* Description
 * Returns the average salary among employees whose title fields match the
 * given title (employees whose id_number is FREE_OFFICE should not be counted
 * in this calculation).
 *
 * Parameters
 * - file: The file to be read (must be already opened)
 * - title: The title of employees to search for
 */

float average_salary_by_title(FILE *file, enum title_t title) {
  assert(file != NULL);
  assert((title >= 0) && (title <= TITLE_MAX));

  rewind(file);
  int total_salary = 0.0;
  int total_employees = 0.0;
  while (1) {
    employee_t employee = BAD_EMPLOYEE;

    if (fread(&employee, sizeof(employee_t), 1, file) != 1) {
      break;
    }

    if (employee.id_number == FREE_OFFICE) {
      continue;
    }

    if (employee.title != title) {
      continue;
    }

    total_salary += employee.salary;
    total_employees++;
  }

  if (total_employees == 0.0) {
    return NO_EMPLOYEE;
  }
  return total_salary / total_employees;
} /* average_salary_by_title() */

/* Description
 * Searches the file for an employee_t whose ID number matches the value of
 * the second argument.
 *
 * Parameters
 * - file: The file to be read (must be already opened)
 * - id: The id of the employee to search for
 */

employee_t find_employee_by_id(FILE *file, int id) {
  assert(file != NULL);
  assert(id > 0);

  rewind(file);
  while (1) {
    employee_t employee = BAD_EMPLOYEE;

    if (fread(&employee, sizeof(employee_t), 1, file) != 1) {
      return BAD_EMPLOYEE;
    }

    if (employee.id_number != id) {
      continue;
    }

    return employee;
  }
  return BAD_EMPLOYEE;
} /* find_employee_by_id() */

/* Description
 * Searches the file for an employee_t whose first name matches the first
 * string argument, and whose last name matches the second string argument.
 *
 * Parameters
 * - file: The file to be read (must be already opened)
 * - first_name: The first name of the employee to search for
 * - last_name: The last name of the employee to search for
 */

employee_t find_employee_by_name(FILE *file, char *first_name,
                                 char *last_name) {
  assert(file != NULL);
  assert(strlen(first_name) < MAX_NAME_LEN);
  assert(strlen(last_name) < MAX_NAME_LEN);

  rewind(file);
  while (1) {
    employee_t employee = BAD_EMPLOYEE;

    if (fread(&employee, sizeof(employee_t), 1, file) != 1) {
      return BAD_EMPLOYEE;
    }

    if (strcmp(employee.first_name, first_name) != 0) {
      continue;
    }
    if (strcmp(employee.last_name, last_name) != 0) {
      continue;
    }

    return employee;
  }
  return BAD_EMPLOYEE;
} /* find_employee_by_name() */

/* Description
 * Increases the salary of the employee with the id_number specified in the
 * second argument by the value specified by the third argument.
 *
 * Parameters
 * - file: The file to be read and written (must be already opened)
 * - id: The id of the employee to give a raise
 * - raise: The amount that the salary will be raised
 */

int give_raise(FILE *file, int id, float raise) {
  assert(file != NULL);
  assert(id > 0);

  rewind(file);
  int record = 0;
  while (1) {
    employee_t employee = BAD_EMPLOYEE;

    if (fread(&employee, sizeof(employee_t), 1, file) != 1) {
      return NO_EMPLOYEE;
    }

    if (employee.id_number != id) {
      record++;
      continue;
    }

    if (employee.salary + raise <= 0) {
      return fire_employee(file, employee);
    }

    employee.salary += raise;

    fseek(file, record * sizeof(employee_t), SEEK_SET);
    if (fwrite(&employee, sizeof(employee_t), 1, file) != 1) {
      return WRITE_ERR;
    }

    return OK;
  }

  return NO_EMPLOYEE;
} /* give_raise() */

/* Description
 * Accepts the id_numbers of two employees and find the earliest time in the
 * week that both are available.
 *
 * Parameters
 * - file: The file to be read (must be already opened)
 * - id_first: The id of the first employee
 * - id_second: The id of the second employee
 */

int schedule_meeting(FILE *file, int id_first, int id_second) {
  assert(file != NULL);
  assert(id_first > 0);
  assert(id_second > 0);

  employee_t employee_first = find_employee_by_id(file, id_first);
  employee_t employee_second = find_employee_by_id(file, id_second);

  if ((employee_first.id_number == FREE_OFFICE) ||
      (employee_second.id_number == FREE_OFFICE)) {
    return NO_EMPLOYEE;
  }

  for (int i = 0; i < N_DAYS; i++) {
    for (int j = 0; j < N_HOURS; j++) {
      if (employee_first.schedule[i][j] != AVAILABLE) {
        continue;
      }
      if (employee_second.schedule[i][j] != AVAILABLE) {
        continue;
      }

      return OFFSET_DAY * i + j + OFFSET_HOUR;
    }
  }

  return NO_OVERLAP;
} /* schedule_meeting() */
