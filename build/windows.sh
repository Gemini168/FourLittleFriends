set -e
sh build/cc.sh project/desktop.c build/desktop
python build/cc.py project/resources.S build/resources.obj
ld -mi386pep -e start --subsystem windows:6.01 -s --dynamicbase --nxcompat --high-entropy-va --stack 0x200000,0x10000 -Map=build/FourFriends.map -o build/FourFriends.exe build/desktop.obj build/resources.obj build/*.def.lib
python build/check_alignment.py build/FourFriends.exe build/desktop.s build/FourFriends.map
