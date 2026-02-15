# Service Center Test Suite

This directory contains CSV files designed to test various scenarios and edge cases of the application. These files are used to validate the robustness of the **Service Center Management System**.

## 1. Stress Test

- **Files:** `stressemployees.csv`, `stressrequests.csv`
- **Description:** Simulates the overloading of a single TV Technician with 10 simultaneous repair requests.
- **Goal:** To verify the queue management mechanism (**Pending Requests**) and ensure the system correctly handles technician capacity limits.

## 2. Skill Mismatch

- **Files:** `skillempolyees.csv`, `skillrequests.csv`
- **Description:** The loaded technicians are specialized only in Fridges and Washing Machines, but a request for a TV repair is received.
- **Goal:** To verify the request allocation logic based on technician specialization (**Skill Matrix**). The request should remain pending.

## 3. Data Validation

- **Files:** `bademployess.csv`, `badrequests.csv`
- **Description:** Files containing intentional malformed data (invalid PIN/CNP, unknown appliance types like "UFO", missing columns).
- **Goal:** To verify application robustness (exception handling via `try-catch`, input validation) and ensure the system handles errors gracefully without crashing.

## 4. Demo

- **Files:** `employees.csv`, `requests.csv`
- **Description:** A balanced scenario with completely valid data and a mix of appliance types.
- **Goal:** To demonstrate the end-to-end functionality, simulation flow, and the correct generation of **Financial Reports**.
