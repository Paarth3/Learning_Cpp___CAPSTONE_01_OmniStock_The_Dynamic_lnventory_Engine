# Inventory Management System (C++)
A **console-based inventory management application** with multi-user authentication and role-based access control. The system allows users to manage and view products based on whether they are logged in as an **Admin** or a **Customer**.

## **Core Features**
1. **Authentication System**
    - Secure login using username and password.
    - Distinguishes between **Admin** and **Customer** roles.
2. **Role-Based Access**
    - **Admins** can add, remove, and project stock for products.
    - **Customers** can view, search, and sort the inventory.
    - Restricted actions are automatically denied.
3. **Dynamic Inventory Management**
    - Inventory uses dynamic memory and automatically resizes as products are added.
    - Products can be removed while maintaining a continuous list.
4. **Product Handling**
    - Each product has an ID, name, price, category, and stock quantity.
    - Inventory can be viewed in a table format.
5. **Search, Sort & Projection**
    - Search products by name.
    - Sort products by price (low to high).
    - Admins can project future stock levels based on an assumption that they will sell 10% of the stock each day.

# Concepts learnt and applied in this project
- **Core Syntax:** Variables, Arithmetic, Input/Output (`cin`/`cout`), Boolean Logic.
- **Control Flow:** If/Else, Switches, Ternary Operators, Logical Operators (`&&`, `||`, `!`).
- **Loops:** While, Do-While, For loops, Break/Continue, Nested Loops.
- **Functions:** Parameters, Return types, Overloading, Recursion, Templates, Pass-by-Value vs. Reference (and `const` reference).
- **Data Structures:**
    - **Arrays:** Static, Multidimensional.
    - **Structs:** Custom data bundles.
    - **Enums:** Named constants.
- **Memory Management:**
    - **Pointers:** Addresses, Null pointers (`nullptr`), Dereferencing.
    - **Dynamic Memory:** Heap allocation (`new`), Deallocation (`delete`), Dynamic Arrays.
- **Object-Oriented Programming (OOP):**
    - **Classes:** Attributes, Methods, Encapsulation (Private/Public).
    - **Constructors:** Default, Parameterized, Overloaded.
    - **Getters/Setters:** Data protection.
    - **Inheritance:** Base and Derived classes.
- **Algorithms:** Linear Search, Bubble Sort, Math functions (`<cmath>`), Randomness (`rand()`).
- **Strings:** String manipulation methods (`.length()`, `.append()`, etc.).
