# PusheenCatfe — Qt/C++ Desktop Application

A desktop café ordering and management application built with **C++ and Qt**.

The project provides a graphical interface for browsing available products, managing a shopping cart, and administering the café menu. Product information is stored in JSON, allowing the application data to persist between launches.

## Screenshots

### Menu
<img width="1120" height="923" alt="image" src="https://github.com/user-attachments/assets/c929e721-c082-43e8-b2ac-265df494c662" />


### Shopping Cart
<img width="1122" height="799" alt="image" src="https://github.com/user-attachments/assets/b1dabd26-797e-419b-9e69-33594ddde71e" />


### Admin Panel
<img width="1111" height="794" alt="image" src="https://github.com/user-attachments/assets/c7a6a812-dd0a-4d61-8132-f011f091ca60" />


## Features

* **Menu browsing** — displays café products in a structured card-based interface
* **Shopping cart** — add products, change quantities, and remove items
* **Product management** — edit product prices and availability through the admin interface
* **Persistent data** — product information is loaded from and saved to a JSON file
* **Graphical interface** — built with Qt Widgets and custom reusable UI components
* **Page navigation** — separate menu, cart, and administration views
* **Product images** — each menu item can have its own associated image
* **Input dialogs** — dedicated dialogs for editing product information

## Technologies

* **C++**
* **Qt / Qt Widgets**
* **JSON**
* **Qt Signals & Slots**
* **Object-Oriented Programming**

## Project Structure

The application is organized into separate classes responsible for different parts of the interface and application logic.

Some of the main components include:

* `MainWindow` — main application window and navigation
* `Product` — represents a café product and its data
* `ProductCard` — visual representation of a menu product
* `CartItem` — represents a product inside the shopping cart
* `AdminCard` — interface for managing product information
* `ResultPage` — displays the result of an order
* `PriceDialog` — dialog for editing product prices
* `jsonhelper` — handles loading and saving product data

This separation helped keep UI components and application responsibilities organized rather than placing all functionality inside the main window.

## Data Storage

Product information is stored in `products.json`.

Each product contains information such as:

```json
{
    "name": "Product name",
    "image": "path/to/image.png",
    "description": "Product description",
    "price": 100,
    "available": true
}
```

The application loads this data when it starts and can update the stored information when changes are made through the administration interface.

## What I Practiced

This project gave me practical experience with several aspects of C++ application development:

* Designing a GUI with **Qt Widgets**
* Applying **object-oriented programming** to a GUI application
* Creating reusable custom widgets
* Connecting components with **signals and slots**
* Managing dynamic UI elements and layouts
* Working with **JSON serialization and file I/O**
* Separating data, UI, and application responsibilities
* Handling user interaction and application state

## Building

### Requirements

* C++ compiler with C++17 or later
* Qt
* Qt Widgets module

### Running the Project

Clone the repository and open the project in **Qt Creator** or your preferred Qt-compatible development environment.
Configure the project with the installed Qt kit, build it, and run the application.

## Project Status

This project was created as a **C++/Qt coursework project** and is also part of my programming portfolio.
The application demonstrates my experience with desktop GUI development, object-oriented C++, event-driven programming, and basic persistent data management.

## License

This project is available for educational purposes.
