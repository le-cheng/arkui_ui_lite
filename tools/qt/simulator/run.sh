# mingw32-make.exe clean

# 遇到错误立刻终止
set -e

# mingw32-make clean
qmake simulator.pro
# mingw32-make clean
mingw32-make.exe -j$(nproc)

# cd libui
# # mingw32-make clean
# mingw32-make.exe -j$(nproc)

# cd ../test
# # mingw32-make clean
# mingw32-make.exe -j$(nproc)

# cd ..
# mingw32-make clean
# mingw32-make.exe -j$(nproc) #2>/dev/null

cd ./libs
./UITest.exe

# cd ./test && mingw32-make clean && mingw32-make -j8