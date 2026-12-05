# Satellite Operations Management System

## 1. Project Overview

A small desktop application for an organisation that manages a limited
number of satellites.

The application will let users maintain satellite records, monitor
simulated satellite data, schedule operations, issue simulated commands,
and review alerts.

This is a **simulation and management application**. It will not connect
to real satellites or transmit real commands.

## 2. Project Goals

-   Build a complete but manageable Qt desktop application.
-   Use **C++** for application logic and custom data structures.
-   Use **QML** for the user interface.
-   Use **MySQL** for persistent storage.
-   Practise BST, Stack, and Queue through useful application features.
-   Keep the modules connected instead of making unrelated screens.

## 3. Main Users

The application is intended for a small satellite-operating organisation
or a university satellite research team.

For this version, assume one organisation and a small fleet of simulated
satellites. A full multi-organisation or multi-user permission system is
outside the initial scope.

## 4. Functional Requirements

### 4.1 Dashboard

The dashboard should show:

-   Total number of registered satellites.
-   Number of satellites by status (for example: Operational, Warning,
    Offline).
-   Recent alerts.
-   Upcoming operations.
-   A short overview of recent command activity.

Selecting a satellite, alert, or operation should open its relevant
details.

### 4.2 Satellite Management

Users should be able to:

-   Add a satellite.
-   View all registered satellites.
-   Search for a satellite by its ID.
-   View a satellite's full details.
-   Edit satellite information.
-   Delete a satellite, subject to any required checks.

Each satellite should have at least:

-   Unique satellite ID.
-   Name.
-   Launch date.
-   Operational status.
-   Battery level.
-   Temperature.
-   Signal strength.
-   Communication status.

Orbital details can be kept simple for this version. Real orbital
calculations are not required.

### 4.3 Satellite Monitoring

The application should generate **simulated telemetry readings** for
each satellite.

At minimum, simulate:

-   Battery level.
-   Temperature.
-   Signal strength.
-   Communication status.

Users should be able to:

-   View the latest readings for each satellite.
-   See readings update periodically while the application is running.
-   View a simple history of stored readings.
-   Identify readings that cross configured warning limits.

The generated values should be clearly treated as simulated data.

### 4.4 Operation Scheduling

Users should be able to:

-   Create an operation for a selected satellite.
-   Set its name, description, and scheduled date/time.
-   View upcoming and previous operations.
-   Edit or cancel an operation that has not been completed.
-   Mark an operation as completed or failed.

Example operation types:

-   Capture imagery.
-   Collect telemetry.
-   Communication session.
-   System check.

For this small version, operations can be scheduled and processed inside
the application. Real satellite pass predictions are not required.

### 4.5 Command Centre

Users should be able to create simulated commands for a satellite.

Example commands:

-   Request telemetry.
-   Change operating mode.
-   Start observation.
-   Activate a simulated subsystem.

Each command should contain:

-   Command ID.
-   Satellite ID.
-   Command type.
-   Creation time.
-   Status.

Suggested command statuses:

-   Waiting.
-   Processing.
-   Completed.
-   Failed.

Commands should enter a queue and be processed in first-in, first-out
order. The application should update their statuses as they are
processed.

No command should be transmitted to real hardware.

### 4.6 Alerts

The application should generate an alert when a simulated telemetry
reading crosses a configured limit or when a simulated operation fails.

Users should be able to:

-   View active alerts.
-   Open an alert to see its details.
-   Acknowledge an alert.
-   Mark an alert as resolved.
-   Review previous alerts.

An alert should contain an ID, related satellite, message, severity,
creation time, and status.

### 4.7 Basic History

Keep a record of important activity, including:

-   Commands created and processed.
-   Operations completed, cancelled, or failed.
-   Alerts generated and resolved.
-   Satellite information changes.

A detailed audit system is not required for the first version.

## 5. Data Structures

Implement these structures yourself in C++. Do not replace them with
`std::map`, `std::stack`, or `std::queue` for the features listed below.

### 5.1 Binary Search Tree (BST)

Possible uses:

-   **Satellite registry:** Store and search satellites using their
    unique IDs.
-   **Operation index:** Keep scheduled operations ordered by scheduled
    time.
-   **Telemetry index:** Search historical readings by timestamp.
-   **Alert index:** Find alerts using their IDs.

Suggested first use: the satellite registry. It gives the BST a clear
purpose and makes insert, search, update, and delete operations useful.

### 5.2 Queue

Possible uses:

-   **Command queue:** Process simulated satellite commands in the order
    they were added.
-   **Telemetry queue:** Hold incoming simulated readings until the
    application processes them.
-   **Alert queue:** Hold newly generated alerts until they are handled
    by the alert system.

Suggested first use: the command queue.

### 5.3 Stack

Possible uses:

-   **Undo:** Store previous satellite or configuration values before an
    edit.
-   **Redo:** Store changes that the user has undone.
-   **Navigation history:** Keep track of recently opened satellite or
    operation details.
-   **Command history:** Allow users to inspect recent commands in
    reverse order.

Suggested first use: an undo/redo feature for satellite information
edits, using two stacks.

## 6. Data Storage

Use MySQL to persist the application's records.

Suggested tables:

-   `satellites`
-   `operations`
-   `commands`
-   `telemetry_records`
-   `alerts`
-   `activity_history`

The database should retain records when the application closes.

The custom data structures are used by the C++ application while it
runs. MySQL remains the persistent source of truth. Data needed after
restarting the application should be loaded from MySQL.

Avoid storing the same record independently in multiple structures
unless there is a clear reason. For example, a BST can index satellite
records while MySQL stores the persistent satellite data.

## 7. Interface Requirements

Use QML to create a clear desktop interface.

The main navigation should provide access to:

1.  Dashboard
2.  Satellites
3.  Monitoring
4.  Operations
5.  Command Centre
6.  Alerts
7.  History

The interface should:

-   Make the selected module clear.
-   Show useful status indicators.
-   Provide tables or lists for records.
-   Provide detail views for selected records.
-   Show validation and error messages.
-   Update monitoring values without requiring the user to reopen the
    page.

Keep the first version's interface focused. Advanced animations,
extensive themes, customisable workspaces, and complex visualisations
are optional and should not delay the working application.

## 8. Technical Requirements

-   **Framework:** Qt 6
-   **UI:** Qt Quick / QML
-   **Application logic:** C++
-   **Language standard:** C++20
-   **Database:** MySQL
-   **Build system:** CMake
-   **QML integration:** `qt_add_qml_module`

Keep application rules, data structures, and processing logic in C++.
QML should display data and send user actions to the C++ layer.

Use suitable Qt model classes or adapters where needed to expose C++
data to QML. These framework types are integration tools; they should
not replace the custom BST, Stack, or Queue implementations.

## 9. Out of Scope

To keep the project achievable, do not include these features in the
initial version:

-   Real satellite communication.
-   Real command transmission.
-   Accurate orbital mechanics or live satellite tracking.
-   Real ground-station hardware integration.
-   Complex orbital visualisation.
-   Multi-organisation support.
-   Advanced user roles and permissions.
-   Machine-learning-based anomaly detection.
-   Mobile application.
-   Highly customisable workspace layouts.

These can be considered later if time allows.

## 10. Suggested Development Order

Build and test one working part at a time.

1.  Create the Qt project structure and main QML window.
2.  Implement the satellite class and custom BST.
3.  Add satellite management screens and connect them to C++.
4.  Add MySQL storage for satellite records.
5.  Implement simulated telemetry generation and monitoring.
6.  Implement the command class and custom Queue.
7.  Add command creation and processing in the UI.
8.  Implement operation scheduling.
9.  Add alert generation and handling.
10. Implement the Stack-based undo/redo feature.
11. Add history and complete the dashboard.
12. Test the full application and handle errors.

## 11. Minimum Completion Criteria

The first version is complete when a user can:

-   Add, search, edit, view, and delete satellites.
-   Close and reopen the application without losing saved satellite
    records.
-   View simulated telemetry that updates while the application is
    running.
-   Create and schedule operations.
-   Add commands and watch them move through the command queue.
-   Receive and manage alerts generated by simulated events.
-   Use the custom BST, Queue, and Stack in the features described
    above.
-   Navigate the application through a working QML interface.

The priority is a small application whose main features work together
reliably, rather than a large application with many unfinished modules.
