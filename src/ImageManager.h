#ifndef IMAGEMANAGER_H_INCLUDED
#define IMAGEMANAGER_H_INCLUDED

#include <vector>
using namespace std;

class ImageManager {

    std::vector<Image*> images;

public:
    ImageManager() {
        images = {};
    }

    void addImage(Image *image) {
        images.push_back(image);
    }

    void render() {
        for(int i=0; i<images.size(); i++) {
            images[i]->render();
        }
    }


};


#endif // IMAGEMANAGER_H_INCLUDED
