## Name

**Satellite Management System** — a Qt desktop app for managing a small satellite fleet and triaging simulated alerts.

## Authentication

- Reuse the existing registration, login, and logout. Require login to open the satellite catalog or alert queue.

## Satellite CRUD

### Fields

| Field | What to store |
| --- | --- |
| Catalog ID | Unique, fixed identifier, such as `SAT-001` |
| Name | Satellite display name |
| Launch date | Date the satellite was launched |
| Orbit type | LEO, MEO, or GEO |
| Status | Active (in service) or inactive (out of service) |

- **LEO (Low Earth Orbit)** is close to Earth, typically below 2,000 km.
- **MEO (Medium Earth Orbit)** lies between LEO and GEO. Navigation satellites often use it.
- **GEO (Geostationary Orbit)** is about 35,786 km above the equator. A satellite there appears to stay over the same spot. [ESA guide to orbit types](https://www.esa.int/ga/articles/about-us/directorates/space-transportation/types-of-orbits)

### Operations

1. **Create** a record. Require all fields, a valid launch date, and a unique catalog ID.
2. **Read** records in catalog ID order. Search by exact ID and open the matching record.
3. **Update** the name, launch date, orbit type, or status. Apply the same validation.
4. **Delete** a record after confirmation.

### Data structure — Binary Search Tree (BST)

Each node in the custom C++ BST holds a satellite record. Compare records by their fixed catalog IDs using string order. Smaller IDs go in the left subtree, and larger IDs go in the right subtree.

| Catalog action | How to use the BST |
| --- | --- |
| Search by ID | Start at the root. Go left for a smaller ID or right for a larger one. Stop when the ID matches or the branch ends. |
| List satellites | Visit the left subtree, the current node, then the right subtree. This in-order traversal returns records in ID order. |
| Create | Follow the search path to an empty branch and insert there. A matching ID means the record already exists. |
| Update | Find the node by ID and change its editable fields. Its fixed ID keeps the node in the same position. |
| Delete | Remove a leaf directly. For one child, replace the node with that child. For two children, replace the node’s record with the smallest record in its right subtree, then remove that successor node. |

**Startup and saves.** Save the catalog to persistent storage. On startup, load the saved records, sort them by ID, and build the tree by picking the middle record as the root, then repeating for each half. During CRUD, apply changes to the tree only after the save succeeds.

**Example.** With `SAT-005` at the root, `SAT-003` on the left, and `SAT-007` on the right, searching for `SAT-007` visits just two nodes. Listing the catalog visits `SAT-003` → `SAT-005` → `SAT-007`.

Search, insertion, and deletion take **O(h)** for tree height `h`. That is **O(log n)** when the tree is balanced and **O(n)** if it becomes a chain. Listing takes **O(n)** because it visits every record.

## Telemetry Events — Mission Control Alert Triage

Telemetry is satellite status data, such as battery level or communication status. The operator picks a satellite and triggers a simulated event.

| Event | Reading shown in satellite details | Severity |
| --- | --- | --- |
| Low Battery | Battery drops to 15% | Warning |
| Signal Loss | Communication goes offline | Critical |
| Signal Restored | Communication comes online | Info |

1. Update the selected reading and queue an alert with the satellite ID and name, event, severity, and creation time. Keep the latest simulated readings and pending alerts in memory. Show “No reading yet” until a value is simulated.
2. Show the next alert and the pending count.
3. Acknowledge the displayed alert to remove it. Show the next alert or an empty state.

### Data structure — Max-heap

Implement an array-backed priority queue in C++. Higher severity comes first. Break ties by insertion order. The root gives the next alert in **O(1)**. Adding an alert or removing the root takes **O(log n)**.

**Demo** — Add Low Battery for A, then Signal Loss for B and C. Acknowledge them in order **B → C → A**.

## Technical setup

Use Qt 6 and CMake, QML for the interface, and C++20 for application logic and data structures.

## Three-day plan

- **Day 1** — Build CRUD, exact-ID search, and the sorted catalog. Verify records survive restart and the catalog stays sorted after deleting a node with two children.
- **Day 2** — Implement the heap and event presets. Verify severity order and ties.
- **Day 3** — Connect telemetry and alert views. Verify reading updates, acknowledgment, and the empty state.
