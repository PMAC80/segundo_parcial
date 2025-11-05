# Gestión de Compra de Materia Prima (Proyecto)

Este proyecto es una aplicación de consola en Python para gestionar la compra de materia prima para una empresa que fabrica "Productos de Goma".

Características realizadas (según consigna):
- 1. Cargar Artículos (se proveen artículos de ejemplo)
- 2. Cargar Proveedores (CRUD en memoria; puede pre-cargar algunos proveedores)
- 3. Cargar Empleados (se proveen empleados de ejemplo)
- 4. Cargar Pedidos de Artículos asignados a los Proveedores
- 5. Mostrar los pedidos a los Proveedores (se imprimen por consola)

Arquitectura y decisiones rápidas:
- Lenguaje: Python 3 (estructura simple para consola)
- IOC: `AppController` recibe repositorios por inyección (proveedores y pedidos)
- SOLID/GRASP: responsabilidades separadas (modelos, repositorios, controladora). ProviderRepository implementa CRUD (sólo Provider es persistido con operaciones completas, como pide la consigna).
- RAII: en Python se observa el manejo de recursos en objetos; no hay archivos abiertos de forma permanente.

Mini-diagrama de clases (texto):

Article(id, name, unit_price)
Provider(id, name, contact)
Employee(id, name, position)
OrderItem(article: Article, quantity)
Order(id, provider: Provider, items: List[OrderItem], created_by: Employee)

Repositorios:
ProviderRepository: create/list/find/update/delete
OrderRepository: create/list/list_by_provider

Controller:
AppController(provider_repo, order_repo) -> coordina cargas y creación de pedidos

Cómo ejecutar (PowerShell):

1. Desde la carpeta del proyecto ejecutar:

python -m src.main

Eso lanza la app de consola y muestra el menú.

Notas:
- El CRUD pedido para Proveedores está implementado (en memoria). Los datos persisten solo durante la ejecución.
- Si querés, puedo añadir guardado a archivo JSON o una pequeña interfaz gráfica.
