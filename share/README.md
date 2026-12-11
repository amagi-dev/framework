# READ ME





## Anarchy Linux case
```.sh
sudo pacman -Syu directx-shader-compiler
sudo env OMARCHY_ALLOW_DIRECT_PACMAN=1 pacman -Syu
```

## Build commands
```.sh
git clone --recursive https://github.com/libsdl-org/SDL
mkdir build && cmake -S . -B "build" -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DSDL_SHARED=ON -DSDL_STATIC=ON && cmake --build "build" && sudo cmake --install "build"
```

```.sh
git clone --recursive https://github.com/libsdl-org/SDL_shadercross.git
mkdir build && cmake -S . -B "build" -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DSDL3_DIR=./../SDL/build -DSDLSHADERCROSS_VENDORED=ON -DSDLSHADERCROSS_CLI=ON -DSDLSHADERCROSS_STATIC=ON && cmake --build "build" && sudo cmake --install "build"
```

```.sh
git clone --recursive https://github.com/g-truc/glm
mkdir build && cmake -S . -B "build" -G "Ninja" -DCMAKE_BUILD_TYPE=Release && cmake --build "build" && sudo cmake --install "build"
```

```.sh
git clone --recursive https://github.com/assimp/assimp
mkdir build && cmake -S . -B "build" -G "Ninja" -DASSIMP_BUILD_ZLIB=ON -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=OFF && cmake --build "build" && sudo cmake --install "build"
```



## Library info

| Name | Version | description |
| :--- | :--- | :--- |
| SDL3 | `3.4.x` | SDL3 |
| glm | `1.0.x` | math |
| SDL_shadercross | `master` | shader compiler |
| assimp | `6.0.x` | animation importer |
| Box3D | `master` | physics |





## Command list

### font convert to binaray for linux
```.sh
objcopy -I binary -O elf64-x86-64 --rename-section .data=.rodata,alloc,load,readonly,data,contents MyFont.ttf font_data.o


# シンボル確認
nm -C font_data.o | grep _binary_

# または静的ライブラリ（.a）の中身を確認する場合
nm -C libyour_fonts.a | grep _binary
```



