#include <iostream>
#include <string>
#include <stdexcept>
#include "LinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "DoublyLinkedList.h"
using namespace std;

void titulo(string texto) {
    cout << endl << "==================================================" << endl;
    cout << texto << endl;
    cout << "==================================================" << endl;
}

void caso(string texto) {
    cout << endl << "--- " << texto << " ---" << endl;
}

string siNo(bool valor) {
    return valor ? "si" : "no";
}

void pruebaLinkedList() {
    titulo("LISTA LIGADA SIMPLE (head y tail)");
    LinkedList<int> lista;

    caso("Caso 1: lista vacia");
    cout << "Lista: ";
    lista.print();
    cout << "Tamano: " << lista.getSize() << "  Vacia: " << siNo(lista.isEmpty()) << endl;
    try {
        lista.pop_front();
    } catch (out_of_range& e) {
        cout << "pop_front() -> ERROR controlado: " << e.what() << endl;
    }

    caso("Caso 2: un solo elemento");
    lista.push_back(10);
    cout << "push_back(10) -> ";
    lista.print();
    cout << "Tamano: " << lista.getSize() << endl;
    cout << "pop_front() -> " << lista.pop_front() << endl;
    cout << "Lista: ";
    lista.print();
    cout << "Vacia: " << siNo(lista.isEmpty()) << endl;
    lista.push_back(20);
    cout << "push_back(20) despues de vaciarla (tail se reinicio bien) -> ";
    lista.print();

    caso("Caso 3: operaciones en los extremos");
    lista.push_front(5);
    cout << "push_front(5)  -> ";
    lista.print();
    lista.push_front(1);
    cout << "push_front(1)  -> ";
    lista.print();
    lista.push_back(30);
    cout << "push_back(30)  -> ";
    lista.print();
    lista.push_back(40);
    cout << "push_back(40)  -> ";
    lista.print();
    cout << "Tamano: " << lista.getSize() << endl;
    cout << "pop_front() -> " << lista.pop_front() << endl;
    cout << "pop_front() -> " << lista.pop_front() << endl;
    cout << "Lista: ";
    lista.print();
    cout << "Tamano: " << lista.getSize() << endl;
}

void pruebaStack() {
    titulo("PILA (sobre LinkedList)");
    Stack<int> pila;

    caso("Caso 1: pila vacia");
    cout << "Vacia: " << siNo(pila.isEmpty()) << "  Tamano: " << pila.size() << endl;
    try {
        pila.pop();
    } catch (out_of_range& e) {
        cout << "pop()  -> ERROR controlado: " << e.what() << endl;
    }
    try {
        pila.peek();
    } catch (out_of_range& e) {
        cout << "peek() -> ERROR controlado: " << e.what() << endl;
    }

    caso("Caso 2: un solo elemento");
    pila.push(7);
    cout << "push(7) -> peek(): " << pila.peek() << "  Tamano: " << pila.size() << endl;
    cout << "pop() -> " << pila.pop() << endl;
    cout << "Vacia: " << siNo(pila.isEmpty()) << endl;
    try {
        pila.pop();
    } catch (out_of_range& e) {
        cout << "pop() otra vez -> ERROR controlado: " << e.what() << endl;
    }

    caso("Caso 3: varios elementos (LIFO)");
    pila.push(1);
    pila.push(2);
    pila.push(3);
    cout << "push(1), push(2), push(3) -> tope a la izquierda: ";
    pila.print();
    cout << "peek(): " << pila.peek() << "  Tamano: " << pila.size() << endl;
    while (!pila.isEmpty()) {
        cout << "pop() -> " << pila.pop() << endl;
    }
    cout << "Vacia: " << siNo(pila.isEmpty()) << endl;
}

void pruebaQueue() {
    titulo("FILA (sobre LinkedList)");
    Queue<string> fila;

    caso("Caso 1: fila vacia");
    cout << "Vacia: " << siNo(fila.isEmpty()) << "  Tamano: " << fila.size() << endl;
    try {
        fila.dequeue();
    } catch (out_of_range& e) {
        cout << "dequeue() -> ERROR controlado: " << e.what() << endl;
    }
    try {
        fila.front();
    } catch (out_of_range& e) {
        cout << "front()   -> ERROR controlado: " << e.what() << endl;
    }

    caso("Caso 2: un solo elemento");
    fila.enqueue("A");
    cout << "enqueue(A) -> front(): " << fila.front() << "  Tamano: " << fila.size() << endl;
    cout << "dequeue() -> " << fila.dequeue() << endl;
    cout << "Vacia: " << siNo(fila.isEmpty()) << endl;
    try {
        fila.dequeue();
    } catch (out_of_range& e) {
        cout << "dequeue() otra vez -> ERROR controlado: " << e.what() << endl;
    }

    caso("Caso 3: varios elementos (FIFO)");
    fila.enqueue("A");
    fila.enqueue("B");
    fila.enqueue("C");
    cout << "enqueue(A), enqueue(B), enqueue(C) -> frente a la izquierda: ";
    fila.print();
    cout << "front(): " << fila.front() << "  Tamano: " << fila.size() << endl;
    while (!fila.isEmpty()) {
        cout << "dequeue() -> " << fila.dequeue() << endl;
    }
    cout << "Vacia: " << siNo(fila.isEmpty()) << endl;
}

void imprimirAmbos(DoublyLinkedList<int>& lista) {
    cout << "  adelante: ";
    lista.printForward();
    cout << "  atras:    ";
    lista.printBackward();
    cout << "  tamano:   " << lista.getSize() << endl;
}

void pruebaDoublyLinkedList() {
    titulo("LISTA DOBLEMENTE LIGADA");
    DoublyLinkedList<int> lista;

    caso("Caso 1: lista vacia");
    imprimirAmbos(lista);
    cout << "find(99) -> " << (lista.find(99) == nullptr ? "nullptr (no existe)" : "encontrado") << endl;
    try {
        lista.deleteNode(lista.find(99));
    } catch (invalid_argument& e) {
        cout << "deleteNode(find(99)) -> ERROR controlado: " << e.what() << endl;
    }
    try {
        lista.insertAfter(lista.getHead(), 1);
    } catch (invalid_argument& e) {
        cout << "insertAfter(head, 1) -> ERROR controlado: " << e.what() << endl;
    }

    caso("Caso 2: un solo elemento");
    lista.addFirst(10);
    cout << "addFirst(10):" << endl;
    imprimirAmbos(lista);
    cout << "  head == tail: " << siNo(lista.getHead() == lista.getTail()) << endl;
    lista.deleteNode(lista.getHead());
    cout << "deleteNode(head):" << endl;
    imprimirAmbos(lista);
    cout << "  head y tail nulos: " << siNo(lista.getHead() == nullptr && lista.getTail() == nullptr) << endl;

    caso("Caso 3: insercion en los extremos y despues de un nodo");
    lista.addLast(20);
    lista.addFirst(10);
    lista.addLast(40);
    cout << "addLast(20), addFirst(10), addLast(40):" << endl;
    imprimirAmbos(lista);
    lista.insertAfter(lista.find(20), 30);
    cout << "insertAfter(nodo 20, 30) (en medio):" << endl;
    imprimirAmbos(lista);
    lista.insertAfter(lista.getTail(), 50);
    cout << "insertAfter(tail, 50) (tail se actualiza):" << endl;
    imprimirAmbos(lista);
    cout << "  tail ahora es: " << lista.getTail()->data << endl;

    caso("Caso 4: eliminacion en los extremos y en medio");
    lista.deleteNode(lista.getHead());
    cout << "deleteNode(head):" << endl;
    imprimirAmbos(lista);
    lista.deleteNode(lista.getTail());
    cout << "deleteNode(tail):" << endl;
    imprimirAmbos(lista);
    lista.deleteNode(lista.find(30));
    cout << "deleteNode(nodo 30) (en medio):" << endl;
    imprimirAmbos(lista);
}

int main() {
    pruebaLinkedList();
    pruebaStack();
    pruebaQueue();
    pruebaDoublyLinkedList();
    cout << endl << "Todas las pruebas terminaron sin cerrar el programa." << endl;
    return 0;
}
