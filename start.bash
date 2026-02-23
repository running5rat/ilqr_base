cd build
cmake -DCMAKE_INSTALL_PREFIX=../.dist ..
make -j8
make install
cd ..
rsync -aP .dist .deps
mainboard -d .deps/dag/lxl_planning_test.dag -p planning > log.log 2>&1
