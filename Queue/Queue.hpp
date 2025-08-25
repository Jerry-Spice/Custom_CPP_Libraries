#ifndef QUEUE_h
#define QUEUE_h

template <typename T>
class Queue {
    private:
        T contents[];
        int capacity;
        int size;
        void increaseCapacity();
    public:
        Queue(T data[], int size) {
            
        }

};

#endif