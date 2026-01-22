#include <iostream>
#include <string>
using namespace std;

class PatientQueue {
private:
    int arr[100];        // Array to store patient IDs
    int front, rear;     // Indices for the front and rear of the queue
    int idCount;         // Keeps track of next patient ID

public:
    // Constructor initializes empty queue
    PatientQueue() {
        front = -1;
        rear = -1;
        idCount = 1;
    }

    // Register a new patient (enqueue)
    void RegisterPatient() {
        if (rear == 99) {
            cout << "Queue Overflow" << endl;
            return;
        }

        int id = idCount++;
        if (front == -1)
            front = 0; // first patient
        arr[++rear] = id;

        cout << "Patient registered with id " << id << endl;
    }

    // Serve a patient (dequeue)
    void ServePatient() {
        if (front == -1 || front > rear) {
            cout << "No patients to serve." << endl;
            return;
        }

        cout << "Serving patient with id " << arr[front++] << endl;
    }

    // Cancel all patients (reset queue)
    void cancelALL() {
        front = -1;
        rear = -1;
        cout << "All Patients canceled" << endl;
    }

    // Check if doctor can go home (queue empty)
    bool CanDoctorGoHome() {
        return (front == -1 || front > rear);
    }

    // Display all waiting patients
    void showAllPatients() {
        if (CanDoctorGoHome()) {
            cout << "No patients waiting" << endl;
            return;
        }

        cout << "Waiting patients by ID: ";
        for (int i = front; i <= rear; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};
