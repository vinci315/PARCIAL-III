//Autor: Erick Rhenals 6902510053
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <cctype>
#include<algorithm>

using namespace std;

// ============================================================
// ESTRUCTURAS
// ============================================================

struct Usuario {
    int idUsuario;
    string nombre;
    string correoElectronico;
    string contrasena;
    string direccion;
    string metodoDePago;
    bool tieneBono50; // MODIFICADO: Para rastrear si el usuario ganó el bono
};

struct Producto {
    int idProducto;
    string nombre;
    string descripcion;
    double precio;
    int stock;
};

struct Comentario {
    int idComentario;
    string productoNombre;
    string usuarioNombre;
    string texto;
    string fecha;
};

struct ItemCarrito {
    Producto producto;
    int cantidad;
};

struct Carrito {
    int idCarrito;
    int idUsuario;
    vector<ItemCarrito> items;
    bool pagado;
};

struct OrdenDeCompra {
    int idOrden;
    Usuario usuario;
    vector<ItemCarrito> productos;
    double subtotal;
    double descuentoBono; // MODIFICADO: Para registrar el descuento del 50% aplicado
    double impuestos;
    double envio;
    double total;
    bool bonoRevisado;
};

// ============================================================
// VARIABLES GLOBALES
// ============================================================

vector<Usuario> usuarios;
vector<Producto> productos;
vector<Comentario> comentarios;
vector<Carrito> carritosGlobales;
vector<OrdenDeCompra> ordenes;

int proximoIdCarrito = 1;
int proximoIdOrden = 1;

bool compararPorStockAsc(const Producto& a, const Producto& b);
void reporteCincoProductosMenorStock();
void reporteComentariosPorFecha();
void reportePrecioMaximoYMinimo();
void menuReportes();
void listarStockBajo();
void listarProductosMasVendidos();
void moduloGananciasYBonos();

bool compararPorStockAsc(const Producto& a, const Producto& b) {
    if (a.stock != b.stock) {
        return a.stock < b.stock;
    }
    return a.idProducto < b.idProducto;
}

// ============================================================
// UTILIDADES
// ============================================================

string aMayusculas(string texto) {
    for (size_t i = 0; i < texto.size(); i++) {
        texto[i] = toupper((unsigned char)texto[i]);
    }
    return texto;
}

double calcularSubtotal(const vector<ItemCarrito>& items) {
    double subtotal = 0.0;
    for (size_t i = 0; i < items.size(); i++) {
        subtotal += items[i].producto.precio * items[i].cantidad;
    }
    return subtotal;
}

string enteroAString(int numero) {
    ostringstream ss;
    ss << numero;
    return ss.str();
}

Usuario* buscarUsuarioPorId(int id) {
    for (size_t i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].idUsuario == id) {
            return &usuarios[i];
        }
    }
    return NULL;
}

Producto* buscarProductoPorId(int id) {
    for (size_t i = 0; i < productos.size(); i++) {
        if (productos[i].idProducto == id) {
            return &productos[i];
        }
    }
    return NULL;
}

// ============================================================
// AGREGAR DATOS INICIALES
// ============================================================

void addU(int id, string nom, string corr, string contra, string dir, string pago) {
    Usuario u;
    u.idUsuario = id;
    u.nombre = nom;
    u.correoElectronico = corr;
    u.contrasena = contra;
    u.direccion = dir;
    u.metodoDePago = pago;
    u.tieneBono50 = false; // MODIFICADO: Inicializa sin bonos
    usuarios.push_back(u);
}

void addP(int id, string nom, string desc, double pre, int stk) {
    Producto p;
    p.idProducto = id;
    p.nombre = nom;
    p.descripcion = desc;
    p.precio = pre;
    p.stock = stk;
    productos.push_back(p);
}

void addC(int id, string pNom, string uNom, string txt, string f) {
    Comentario c;
    c.idComentario = id;
    c.productoNombre = pNom;
    c.usuarioNombre = uNom;
    c.texto = txt;
    c.fecha = f;
    comentarios.push_back(c);
}

void cargarDatos() {
    addU(1, "Juan Perez", "juan.perez@email.com", "Qwerty123", "Carrera 45 #10-20", "Tarjeta de credito");
    addU(2, "Ana Gomez", "ana.gomez@email.com", "Pass456", "Calle 21 #35-50", "PayPal");
    addU(3, "Carlos Ruiz", "carlos.ruiz@email.com", "Segura789", "Avenida Principal #100", "Transferencia bancaria");
    addU(4, "Sofia Martinez", "sofia.martinez@email.com", "Clave987", "Calle 8 #20-30", "Efectivo");
    addU(5, "Diego Fernandez", "diego.fernandez@email.com", "Contra654", "Carrera 77 #40-60", "Tarjeta debito");

    string nombres[] = {
        "Laptop","Smartphone","Tablet","Auriculares","Teclado",
        "Mouse","Monitor","Impresora","Camara","Smartwatch",
        "Silla Gamer","Microondas","Refrigerador","Lavadora","Cafetera",
        "Drone","Bocina Bluetooth","Videocamara","TV LED","Bateria Externa",
        "Disco Duro","Memoria USB","Router","Joystick","Fuente de Poder",
        "SSD","Altavoces","Webcam","Procesador","Motherboard",
        "Memoria RAM","Fuente Solar","Control Remoto","Termostato","Smart Lock",
        "Proyector","Switch Ethernet","Reloj Digital","Luces LED","Estabilizador",
        "Cargador Inalambrico","HDD Externo","Microfono","Altavoz Inteligente","Antena Wi-Fi",
        "Climatizador","Raspberry Pi","Capturadora","Smart Plug","Timbre Inteligente"
    };

    string descripciones[] = {
        "Portatil con pantalla Full HD y SSD de 512GB", "Telefono con camara de 108MP y carga rapida",
        "Dispositivo con pantalla tactil de 10 pulgadas", "Audifonos inalambricos con cancelacion de ruido",
        "Teclado mecanico con iluminacion RGB", "Raton inalambrico con sensor optico de alta precision",
        "Pantalla LED 4K de 27 pulgadas", "Laser multifuncional con Wi-Fi",
        "Camara digital con lente profesional", "Reloj inteligente con GPS y monitoreo cardiaco",
        "Silla ergonomica ajustable con soporte lumbar", "Horno microondas con multiples funciones",
        "Frigorifico doble puerta con sistema No Frost", "Lavadora automatica con capacidad de 10kg",
        "Cafetera express con vaporizador de leche", "Drone con camara 4K y estabilizador",
        "Altavoz portatil con sonido envolvente", "Videocamara profesional con grabacion en 4K",
        "Televisor inteligente de 55 pulgadas con HDR", "Bateria de 20000mAh con carga rapida",
        "Disco duro externo de 2TB", "Pendrive de 128GB", "Router Wi-Fi 6 de alta velocidad",
        "Control inalambrico para videojuegos", "Fuente de alimentacion para PC de 750W",
        "Unidad de almacenamiento SSD de 1TB", "Par de bocinas estereo con subwoofer",
        "Camara web Full HD con microfono integrado", "CPU Intel i7 de ultima generacion",
        "Placa base compatible con procesadores modernos", "Modulo de RAM DDR4 de 16GB",
        "Panel solar portatil con bateria integrada", "Mando universal para TV y dispositivos",
        "Termostato digital programable", "Cerradura electronica con huella digital",
        "Proyector LED con resolucion Full HD", "Switch de red de 8 puertos",
        "Reloj inteligente con pantalla AMOLED", "Tiras LED RGB con control remoto",
        "Estabilizador de voltaje para dispositivos electronicos", "Base de carga inalambrica rapida",
        "Disco duro portatil de 4TB", "Microfono profesional para grabacion",
        "Asistente de voz con altavoz integrado", "Amplificador de senal inalambrico",
        "Aire acondicionado portatil con control remoto", "Kit de desarrollo con Raspberry Pi 4",
        "Placa de captura de video en alta resolucion", "Enchufe inteligente compatible con asistentes virtuales",
        "Timbre con camara y conexion a Wi-Fi"
    };

    double precios[] = {
        89999,49950,29999,12999,8999, 5999,49900,17999,79999,19999,
        29999,12999,119999,59999,14999, 69999,8999,99999,74999,3999,
        12999,2999,19999,7999,8999, 14999,13999,6999,34999,19999,
        7999,24999,2499,9999,19999, 29999,5999,8999,3999,15999,
        4999,17999,14999,12999,7999, 29999,12999,19999,3999,14999
    };

    int stocks[] = {
        10,20,15,25,30, 50,12,18,8,22, 14,40,5,7,35, 9,33,6,11,45,
        28,60,16,20,17, 32,23,37,9,13, 41,4,50,22,6, 12,38,26,55,10,
        30,15,7,20,33, 5,19,8,42,10
    };

    for (int i = 0; i < 50; i++) {
        addP(i + 1, nombres[i], descripciones[i], precios[i], stocks[i]);
    }

    addC(1,"Laptop","Juan Perez","Excelente rendimiento; muy rapida. Me encanta!","2025-05-01");
addC(2,"Smartphone","Ana Gomez","Buena camara pero la bateria dura poco.","2025-05-03");
addC(3,"Tablet","Carlos Ruiz","No me gusto; pantalla de baja calidad.","2025-05-05");
addC(4,"Auriculares","Sofia Martinez","Sonido aceptable pero el material parece fragil.","2025-05-06");
addC(5,"Teclado","Diego Fernandez","Muy buen teclado mecanico; excelente respuesta.","2025-05-08");
addC(6,"Mouse","Ana Gomez","El sensor no es tan preciso como esperaba.","2025-05-10");
addC(7,"Monitor","Carlos Ruiz","Colores vibrantes y buena resolucion. Muy satisfecho.","2025-05-12");
addC(8,"Impresora","Juan Perez","Tarda mucho en imprimir; no me convence.","2025-05-13");
addC(9,"Camara","Sofia Martinez","Increible calidad de imagen; fotos super nitidas.","2025-05-15");
addC(10,"Smartwatch","Diego Fernandez","Buena bateria; pero la pantalla no es muy brillante.","2025-05-18");
addC(11,"Silla Gamer","Lucia Rodriguez","Comodidad espectacular; perfecto para largas sesiones de juego.","2025-05-20");
addC(12,"Microondas","Andres Ramirez","Calienta bien pero hace mucho ruido.","2025-05-22");
addC(13,"Refrigerador","Maria Garcia","Espacioso y enfria rapido; muy recomendado.","2025-05-24");
addC(14,"Lavadora","Javier Martinez","Lava bien pero el ciclo es muy largo.","2025-05-26");
addC(15,"Cafetera","Carolina Lopez","Hace cafe delicioso; facil de usar.","2025-05-28");
addC(16,"Drone","Daniel Castro","Muy divertido pero la bateria dura poco.","2025-05-30");
addC(17,"Bocina Bluetooth","Paola Herrera","Sonido potente y buena conexion Bluetooth.","2025-06-01");
addC(18,"Videocamara","Esteban Rojas","Perfecta para grabaciones profesionales.","2025-06-03");
addC(19,"TV LED","Fernanda Sanchez","Imagen excelente pero el sonido podria mejorar.","2025-06-05");
addC(20,"Bateria Externa","Camilo Torres","Carga bien pero es un poco pesada.","2025-06-07");
addC(21,"Disco Duro","Gabriela Suarez","Gran capacidad de almacenamiento; funciona rapido.","2025-06-09");
addC(22,"Memoria USB","Raul Espinosa","Buen tamaño pero la velocidad de transferencia es baja.","2025-06-11");
addC(23,"Router","Veronica Mendoza","Señal potente; cubre toda la casa.","2025-06-13");
addC(24,"Joystick","Fabio Jimenez","Comodo y resistente; ideal para gaming.","2025-06-15");
addC(25,"Fuente de Poder","Ricardo Vargas","Funciona bien pero los cables son muy cortos.","2025-06-17");
addC(26,"SSD","Silvia Gomez","Velocidad increible; mi PC va mucho mas rapido ahora.","2025-06-19");
addC(27,"Altavoces","Martin Aguilar","Sonido envolvente; muy buena compra.","2025-06-21");
addC(28,"Webcam","Valentina Perez","Imagen clara pero el microfono es deficiente.","2025-06-23");
addC(29,"Procesador","Jose Ramirez","Rendimiento impecable; ideal para gaming y diseño.","2025-06-25");
addC(30,"Motherboard","Natalia Correa","Buenas prestaciones pero la instalacion fue complicada.","2025-06-27");
addC(31,"Memoria RAM","Julio Fernandez","Expande muy bien el rendimiento del sistema.","2025-06-29");
addC(32,"Fuente Solar","Amanda Castro","Energia confiable pero la bateria es pequeña.","2025-07-01");
addC(33,"Control Remoto","Pedro Duarte","Facil de usar; reconoce muchos dispositivos.","2025-07-03");
addC(34,"Termostato","Isabela Medina","Regula bien la temperatura; intuitivo de usar.","2025-07-05");
addC(35,"Smart Lock","Oscar Rodriguez","Seguridad y tecnologia en un solo dispositivo.","2025-07-07");
addC(36,"Proyector","Cristina Vargas","Imagen nitida pero requiere una sala oscura.","2025-07-09");
addC(37,"Switch Ethernet","Mario Hernandez","Buena velocidad de conexion; estable.","2025-07-11");
addC(38,"Reloj Digital","Sofia Ramirez","Pantalla atractiva pero la bateria dura poco.","2025-07-13");
addC(39,"Luces LED","Andrea Gutierrez","Buenas opciones de colores; buen diseño.","2025-07-15");
addC(40,"Estabilizador","Pablo Medina","Protege bien contra variaciones de voltaje.","2025-07-17");
addC(41,"Cargador Inalambrico","Patricia Lopez","Carga rapido pero requiere posicionamiento preciso.","2025-07-19");
addC(42,"HDD Externo","Gonzalo Espinoza","Mucho espacio; resistente y confiable.","2025-07-21");
addC(43,"Microfono","Elena Herrera","Calidad de sonido profesional; ideal para podcast.","2025-07-23");
addC(44,"Altavoz Inteligente","Diego Soto","Responde bien a comandos de voz; util en casa.","2025-07-25");
addC(45,"Antena Wi-Fi","Miguel Rojas","Amplifica bien la señal pero el rango es limitado.","2025-07-27");
addC(46,"Climatizador","Estefania Carrillo","Enfria rapido pero es algo ruidoso.","2025-07-29");
addC(47,"Raspberry Pi","Manuel Vargas","Perfecto para proyectos electronicos y programacion.","2025-07-31");
addC(48,"Capturadora","Luisa Mejia","Ideal para streaming y grabaciones en alta calidad.","2025-08-02");
addC(49,"Smart Plug","Victoria Torres","Muy practico; facil de conectar y configurar.","2025-08-04");
addC(50,"Timbre Inteligente","Federico Montoya","Buena camara; util para seguridad.","2025-08-06");
}

void mostrarCatalogo() {
    cout << "\n===== CATALOGO DE PRODUCTOS =====\n";
    cout << left << setw(4) << "ID" << setw(22) << "Nombre" << setw(12) << "Precio" << setw(7) << "Stock" << endl;
    cout << string(50, '-') << endl;

    for (size_t i = 0; i < productos.size(); i++) {
        cout << left << setw(4) << productos[i].idProducto << setw(22) << productos[i].nombre
             << "$" << setw(11) << fixed << setprecision(2) << productos[i].precio << setw(7) << productos[i].stock << endl;
    }
}

// ============================================================
// LOGICA DE CARRITOS (PUNTO 1)
// ============================================================

int contarCarritosActivos(int idUsuario) {
    int cnt = 0;
    for (size_t i = 0; i < carritosGlobales.size(); i++) {
        if (carritosGlobales[i].idUsuario == idUsuario && !carritosGlobales[i].pagado) {
            cnt++;
        }
    }
    return cnt;
}

int buscarCarritoPorIdYUsuario(int idCarrito, int idUsuario) {
    for (size_t i = 0; i < carritosGlobales.size(); i++) {
        if (carritosGlobales[i].idCarrito == idCarrito && carritosGlobales[i].idUsuario == idUsuario) {
            return (int)i;
        }
    }
    return -1;
}

int buscarCarritoActivo(int idCarrito, int idUsuario) {
    int idx = buscarCarritoPorIdYUsuario(idCarrito, idUsuario);
    if (idx != -1 && !carritosGlobales[idx].pagado) {
        return idx;
    }
    return -1;
}

void listarCarritosUsuario(int idUsuario) {
    cout << "\n--- CARROS DEL USUARIO ---\n";
    bool hay = false;

    for (size_t i = 0; i < carritosGlobales.size(); i++) {
        if (carritosGlobales[i].idUsuario == idUsuario) {
            hay = true;
            cout << "Carrito #" << carritosGlobales[i].idCarrito
                 << " | items: " << carritosGlobales[i].items.size()
                 << " | estado: " << (carritosGlobales[i].pagado ? "PAGADO" : "ACTIVO") << endl;
        }
    }
    if (!hay) cout << "Este usuario no tiene carritos.\n";
}

int crearCarrito(int idUsuario) {
    if (contarCarritosActivos(idUsuario) >= 2) {
        cout << "[!] El usuario ya tiene 2 carritos activos. Pague uno primero.\n";
        return -1;
    }

    Carrito c;
    c.idCarrito = proximoIdCarrito++;
    c.idUsuario = idUsuario;
    c.pagado = false;

    carritosGlobales.push_back(c);
    cout << "[+] Carrito #" << c.idCarrito << " creado correctamente.\n";
    return c.idCarrito;
}

void listarCarrito(int idCarrito, int idUsuario) {
    int idx = buscarCarritoPorIdYUsuario(idCarrito, idUsuario);
    if (idx == -1) {
        cout << "[!] Carrito no encontrado.\n";
        return;
    }

    Carrito& c = carritosGlobales[idx];
    Usuario* u = buscarUsuarioPorId(idUsuario);

    cout << "\n===== CARRITO #" << c.idCarrito << " =====\n";
    cout << "Usuario: " << (u ? u->nombre : "Desconocido") << endl;
    cout << "Estado : " << (c.pagado ? "PAGADO" : "ACTIVO") << endl;

    if (c.items.empty()) {
        cout << "(Carrito vacio)\n";
        return;
    }

    cout << left << setw(4) << "ID" << setw(22) << "Nombre" << setw(8) << "Cant." << setw(12) << "P.Unit." << "Subtotal\n";
    cout << string(55, '-') << endl;

    double subtotal = calcularSubtotal(c.items);
    for (size_t i = 0; i < c.items.size(); i++) {
        const ItemCarrito& it = c.items[i];
        double sub = it.producto.precio * it.cantidad;
        cout << left << setw(4) << it.producto.idProducto << setw(22) << it.producto.nombre << setw(8) << it.cantidad
             << "$" << setw(11) << fixed << setprecision(2) << it.producto.precio << "$" << fixed << setprecision(2) << sub << endl;
    }

    cout << string(55, '-') << endl;
    cout << right << setw(48) << "SUBTOTAL: $" << fixed << setprecision(2) << subtotal << endl;

    // MODIFICADO: Informar en el carrito si se aplicará un bono de descuento
    if (u && u->tieneBono50 && !c.pagado) {
        double descEstimado = subtotal * 0.5;
        cout << right << setw(48) << "BONO ACTIVO (50%): -$" << fixed << setprecision(2) << descEstimado << endl;
        cout << right << setw(48) << "SUBTOTAL CON DESCUENTO: $" << fixed << setprecision(2) << (subtotal - descEstimado) << endl;
    }
}

void agregarAlCarrito(int idCarrito, int idUsuario) {
    int idx = buscarCarritoActivo(idCarrito, idUsuario);
    if (idx == -1) {
        cout << "[!] Carrito invalido o ya pagado.\n";
        return;
    }

    mostrarCatalogo();
    int idProducto, cantidad;
    cout << "ID del producto: "; cin >> idProducto;
    cout << "Cantidad: "; cin >> cantidad;

    if (cantidad <= 0) {
        cout << "[!] La cantidad debe ser mayor que cero.\n";
        return;
    }

    Producto* p = buscarProductoPorId(idProducto);
    if (!p) {
        cout << "[!] Producto no encontrado.\n";
        return;
    }

    if (p->stock < cantidad) {
        cout << "[!] Stock insuficiente. Stock disponible: " << p->stock << endl;
        return;
    }

    for (size_t i = 0; i < carritosGlobales[idx].items.size(); i++) {
        if (carritosGlobales[idx].items[i].producto.idProducto == idProducto) {
            carritosGlobales[idx].items[i].cantidad += cantidad;
            cout << "[+] Se actualizo la cantidad de " << p->nombre << " en el carrito.\n";
            return;
        }
    }

    ItemCarrito item;
    item.producto = *p;
    item.cantidad = cantidad;
    carritosGlobales[idx].items.push_back(item);

    cout << "[+] Producto agregado correctamente al carrito.\n";
}

// ============================================================
// GENERACIÓN DE ARCHIVOS (PUNTO 2)
// ============================================================

void generarOrdenTxt(const OrdenDeCompra& o) {
    ostringstream nombreArchivo;
    nombreArchivo << "orden_" << o.idOrden << "_usuario_" << o.usuario.idUsuario << ".txt";

    ofstream archivo(nombreArchivo.str().c_str());
    if (!archivo.is_open()) {
        cout << "[ERROR] No se pudo crear el archivo de orden.\n";
        return;
    }

    archivo << "========================================\n";
    archivo << "              ORDEN DE COMPRA\n";
    archivo << "========================================\n";
    archivo << "ID ORDEN : " << o.idOrden << "\n";
    archivo << "USUARIO  : " << o.usuario.idUsuario << "\n";
    archivo << "NOMBRE   : " << o.usuario.nombre << "\n";
    archivo << "DIRECCION: " << o.usuario.direccion << "\n";
    archivo << "----------------------------------------\n";
    archivo << "PRODUCTOS\n";
    archivo << left << setw(4) << "ID" << setw(22) << "Nombre" << setw(8) << "Cant." << setw(12) << "P.Unit." << "Subtotal\n";
    archivo << string(55, '-') << "\n";

    for (size_t i = 0; i < o.productos.size(); i++) {
        const ItemCarrito& it = o.productos[i];
        archivo << left << setw(4) << it.producto.idProducto << setw(22) << it.producto.nombre << setw(8) << it.cantidad
                << "$" << setw(11) << fixed << setprecision(2) << it.producto.precio << "$" << fixed << setprecision(2) << (it.producto.precio * it.cantidad) << "\n";
    }

    archivo << string(55, '-') << "\n";
    archivo << right << setw(45) << "SUBTOTAL : $" << fixed << setprecision(2) << o.subtotal << "\n";
    
    // MODIFICADO: Incluir el bono de descuento si se aplicó
    if (o.descuentoBono > 0) {
        archivo << right << setw(45) << "DESCUENTO BONO (50%): -$" << fixed << setprecision(2) << o.descuentoBono << "\n";
    }
    
    archivo << right << setw(45) << "IMPUESTOS : $" << fixed << setprecision(2) << o.impuestos << "\n";
    archivo << right << setw(45) << "ENVIO     : $" << fixed << setprecision(2) << o.envio << "\n";
    archivo << right << setw(45) << "TOTAL     : $" << fixed << setprecision(2) << o.total << "\n";
    archivo << "========================================\n";

    archivo.close();
    cout << "[+] Archivo de orden generado: " << nombreArchivo.str() << endl;
}

void pagarCarrito(int idCarrito, int idUsuario) {
    int idx = buscarCarritoActivo(idCarrito, idUsuario);
    if (idx == -1) {
        cout << "[!] Carrito invalido o ya pagado.\n";
        return;
    }

    Carrito& c = carritosGlobales[idx];
    if (c.items.empty()) {
        cout << "[!] El carrito esta vacio.\n";
        return;
    }

    Usuario* u = buscarUsuarioPorId(idUsuario);
    if (!u) {
        cout << "[!] Usuario no encontrado.\n";
        return;
    }

    for (size_t i = 0; i < c.items.size(); i++) {
        Producto* p = buscarProductoPorId(c.items[i].producto.idProducto);
        if (!p) {
            cout << "[!] Producto no encontrado en inventario.\n";
            return;
        }
        if (p->stock < c.items[i].cantidad) {
            cout << "[!] No hay stock suficiente para " << p->nombre
                 << ". Stock actual: " << p->stock << endl;
            return;
        }
    }

    OrdenDeCompra o;
    o.idOrden = proximoIdOrden++;
    o.usuario = *u;
    o.productos = c.items;
    o.subtotal = calcularSubtotal(o.productos);
    o.bonoRevisado = false;

    if (u->tieneBono50) {
        o.descuentoBono = o.subtotal * 0.5;
        u->tieneBono50 = false;
        cout << "[PROMO] ¡Bono del 50% de descuento aplicado con exito a esta compra!\n";
    } else {
        o.descuentoBono = 0.0;
    }

    double subtotalNeto = o.subtotal - o.descuentoBono;
    o.impuestos = subtotalNeto * 0.19;
    o.envio = (subtotalNeto >= 500000.0) ? 0.0 : 15000.0;
    o.total = subtotalNeto + o.impuestos + o.envio;

    for (size_t i = 0; i < c.items.size(); i++) {
        Producto* p = buscarProductoPorId(c.items[i].producto.idProducto);
        if (p) {
            p->stock -= c.items[i].cantidad;
        }
    }

    ordenes.push_back(o);
    c.pagado = true;

    cout << "\n[=] RESUMEN DE LA ORDEN #" << o.idOrden << "\n";
    cout << "    Subtotal : $" << fixed << setprecision(2) << o.subtotal << "\n";
    if (o.descuentoBono > 0) {
        cout << "    Descuento 50%: -$" << fixed << setprecision(2) << o.descuentoBono << "\n";
    }
    cout << "    Impuestos: $" << fixed << setprecision(2) << o.impuestos << "\n";
    cout << "    Envio    : $" << fixed << setprecision(2) << o.envio << "\n";
    cout << "    TOTAL    : $" << fixed << setprecision(2) << o.total << "\n";

    generarOrdenTxt(o);
}

// ============================================================
// PRODUCTOS MÁS VENDIDOS (PUNTO 3)
// ============================================================

void listarProductosMasVendidos() {
    cout << "\n===== PRODUCTOS MAS VENDIDOS =====\n";
    cout << left << setw(5) << "ID" << setw(22) << "Nombre" << setw(10) << "Cant.Vend" << "Ordenes en que se vendio\n";
    cout << string(65, '-') << endl;

    bool huboVentas = false;

    for (size_t i = 0; i < productos.size(); i++) {
        int idProd = productos[i].idProducto;
        int totalVendido = 0;
        string listaOrdenes = "";

        for (size_t j = 0; j < ordenes.size(); j++) {
            for (size_t k = 0; k < ordenes[j].productos.size(); k++) {
                if (ordenes[j].productos[k].producto.idProducto == idProd) {
                    totalVendido += ordenes[j].productos[k].cantidad;
                    listaOrdenes += "#" + enteroAString(ordenes[j].idOrden) + " ";
                }
            }
        }

        if (totalVendido > 0) {
            huboVentas = true;
            cout << left << setw(5) << idProd << setw(22) << productos[i].nombre << setw(10) << totalVendido << listaOrdenes << endl;
        }
    }

    if (!huboVentas) {
        cout << "Aun no se han realizado ventas en la plataforma.\n";
    }
}

// ============================================================
// MODULO DE GANANCIAS Y BONOS (PUNTO 4)
// ============================================================

void moduloGananciasYBonos() {
    cout << "\n===== MODULO DE GANANCIAS Y BONOS (PUNTO 4) =====\n";

    double totalSubtotales = 0.0;
    double totalImpuestos = 0.0;
    double totalGanancias = 0.0;

    for (size_t i = 0; i < ordenes.size(); i++) {
        totalSubtotales += ordenes[i].subtotal;
        totalImpuestos += ordenes[i].impuestos;
        totalGanancias += ordenes[i].total;
    }

    cout << "[a] Historial Acumulado de la Plataforma:\n";
    cout << "    Subtotal Total  : $" << fixed << setprecision(2) << totalSubtotales << endl;
    cout << "    Impuestos Totales: $" << fixed << setprecision(2) << totalImpuestos << endl;
    cout << "    Total Neto      : $" << fixed << setprecision(2) << totalGanancias << endl;

    double x;
    cout << "\n[b] Ingrese el valor 'x' limite para otorgar bonos de descuento: ";
    cin >> x;

    cout << "\n--- Verificando ordenes que superan el valor $" << x << " ---\n";
    bool seAsignaronBonos = false;

    for (size_t i = 0; i < ordenes.size(); i++) {
        if (ordenes[i].total > x && !ordenes[i].bonoRevisado) {
            seAsignaronBonos = true;
            ordenes[i].bonoRevisado = true;

            Usuario* u = buscarUsuarioPorId(ordenes[i].usuario.idUsuario);
            if (u) {
                if (!u->tieneBono50) {
                    u->tieneBono50 = true;
                    cout << " -> [BONO ASIGNADO] La Orden #" << ordenes[i].idOrden
                         << " de " << u->nombre << " (Total: $" << fixed << setprecision(2) << ordenes[i].total
                         << ") supero el valor X. ¡Se le otorgo 50% de descuento para su proximo carro!\n";
                } else {
                    cout << " -> [INFO] El usuario " << u->nombre << " ya cuenta con un bono activo.\n";
                }
            }
        }
    }

    if (!seAsignaronBonos) {
        cout << "Ninguna orden nueva ha superado el valor de $" << x << ".\n";
    }
}
// ============================================================
// NUEVAS FUNCIONES PARCIAL FINAL
// ============================================================
void reporteCincoProductosMenorStock() {
    cout << "\n===== REPORTE: 5 PRODUCTOS CON MENOR STOCK =====\n";

    if (productos.empty()) {
        cout << "No hay productos cargados.\n";
        return;
    }

    vector<Producto> copia = productos;
    sort(copia.begin(), copia.end(), compararPorStockAsc);

    cout << left << setw(12) << "idProducto" << setw(25) << "nombre" << "stock\n";
    cout << string(45, '-') << endl;

    int limite = (copia.size() < 5) ? (int)copia.size() : 5;
    for (int i = 0; i < limite; i++) {
        cout << left << setw(12) << copia[i].idProducto
             << setw(25) << copia[i].nombre
             << copia[i].stock << endl;
    }
}

void reporteComentariosPorFecha() {
    cout << "\n===== REPORTE: CANTIDAD DE COMENTARIOS POR FECHA =====\n";

    string fecha;
    cout << "Ingrese la fecha (YYYY-MM-DD): ";
    cin >> fecha;

    int contador = 0;
    for (size_t i = 0; i < comentarios.size(); i++) {
        if (comentarios[i].fecha == fecha) {
            contador++;
        }
    }

    cout << left << setw(15) << "fecha" << "cantidad\n";
    cout << string(30, '-') << endl;
    cout << left << setw(15) << fecha << contador << endl;
}

void reportePrecioMaximoYMinimo() {
    cout << "\n===== REPORTE: PRECIO MAXIMO Y MINIMO =====\n";

    if (productos.empty()) {
        cout << "No hay productos cargados.\n";
        return;
    }

    Producto* minProd = &productos[0];
    Producto* maxProd = &productos[0];

    for (size_t i = 1; i < productos.size(); i++) {
        if (productos[i].precio < minProd->precio) {
            minProd = &productos[i];
        }
        if (productos[i].precio > maxProd->precio) {
            maxProd = &productos[i];
        }
    }

    cout << left << setw(10) << "Tipo" << setw(12) << "idProducto" << setw(25) << "nombre" << "precio\n";
    cout << string(55, '-') << endl;

    cout << left << setw(10) << "Minimo"
         << setw(12) << minProd->idProducto
         << setw(25) << minProd->nombre
         << "$" << fixed << setprecision(2) << minProd->precio << endl;

    cout << left << setw(10) << "Maximo"
         << setw(12) << maxProd->idProducto
         << setw(25) << maxProd->nombre
         << "$" << fixed << setprecision(2) << maxProd->precio << endl;
}

void menuReportes() {
    int opcion;
    do {
        cout << "\n========== MENU DE REPORTES ==========\n";
        cout << "1. Productos mas vendidos\n";
        cout << "2. Productos con stock bajo (<15)\n";
        cout << "3. Ganancias y bonos (Punto 4)\n";
        cout << "4. 5 productos con menor stock\n";
        cout << "5. Cantidad de comentarios por fecha\n";
        cout << "6. Precio maximo y minimo\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            listarProductosMasVendidos();
            system("pause");
        } else if (opcion == 2) {
            listarStockBajo();
            system("pause");
        } else if (opcion == 3) {
            moduloGananciasYBonos();
            system("pause");
        } else if (opcion == 4) {
            reporteCincoProductosMenorStock();
            system("pause");
        } else if (opcion == 5) {
            reporteComentariosPorFecha();
            system("pause");
        } else if (opcion == 6) {
            reportePrecioMaximoYMinimo();
            system("pause");
        }
    } while (opcion != 0);
}


// ============================================================
// REQUERIMIENTOS EXTRAS / MENÚS
// ============================================================

int login() {
    string correo, clave;
    cout << "Correo: "; cin >> correo;
    cout << "Contrasena: "; cin >> clave;

    for (size_t i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].correoElectronico == correo && usuarios[i].contrasena == clave) {
            return usuarios[i].idUsuario;
        }
    }
    return -1;
}

void listarStockBajo() {
    cout << "\n--- PRODUCTOS CON STOCK MENOR A 15 ---\n";
    for (size_t i = 0; i < productos.size(); i++) {
        if (productos[i].stock < 15) {
            cout << productos[i].idProducto << ". " << productos[i].nombre << " - Stock: " << productos[i].stock << endl;
        }
    }
}

void menuCarrito(int idUsuario) {
    Usuario* u = buscarUsuarioPorId(idUsuario);
    if (!u) return;

    int opcion;
    do {
        cout << "\n----- MENU CARRITO | " << u->nombre << " -----\n";
        cout << "Carritos activos: " << contarCarritosActivos(idUsuario) << "/2\n";
        listarCarritosUsuario(idUsuario);

        cout << "\n1. Crear nuevo carrito\n";
        cout << "2. Ver productos de un carrito\n";
        cout << "3. Agregar producto a carrito\n";
        cout << "4. Pagar carrito (genera orden)\n";
        cout << "0. Volver\n";
        cout << "Opcion: "; cin >> opcion;

        if (opcion == 1) { crearCarrito(idUsuario); system("pause"); }
        else if (opcion == 2) { int idC; cout << "Numero de carrito: "; cin >> idC; listarCarrito(idC, idUsuario); system("pause"); }
        else if (opcion == 3) { int idC; cout << "Numero de carrito: "; cin >> idC; agregarAlCarrito(idC, idUsuario); system("pause"); }
        else if (opcion == 4) { int idC; cout << "Numero de carrito a pagar: "; cin >> idC; pagarCarrito(idC, idUsuario); system("pause"); }
    } while (opcion != 0);
}

void menuPrincipal(int idUsuario) {
    int opcion;
    do {
        cout << "\n========== TIENDA ONLINE ==========\n";
        cout << "1. Ingresar al modulo de compras (Carritos)\n";
        cout << "2. Ver catalogo completo de productos\n";
        cout << "3. Menus de reportes\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            menuCarrito(idUsuario);
        }
        else if (opcion == 2) {
            mostrarCatalogo();
            system("pause");
        }
        else if (opcion == 3) {
            menuReportes();
        }
    } while (opcion != 0);
}

int main() {
    cargarDatos();

    cout << "===== INICIO DE SESION =====\n";
    int idUsuario = login();

    if (idUsuario == -1) {
        cout << "Usuario invalido\n";
        return 0;
    }

    cout << "Inicio de sesion exitoso.\n";
    menuPrincipal(idUsuario);

    cout << "\nHasta pronto!\n";
    return 0;
}
