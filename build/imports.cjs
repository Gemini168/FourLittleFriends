const fs=require('fs')
let labels=fs.readFileSync('project/winapi.h','utf8').match(/^extern[^;]+;/gm).map(s=>s.split('(')[0].split(' ').pop())
const defs={kernel32:[],user32:[],gdi32:[],shell32:[],winmm:[]}
for(const name of labels){
 const mod=/^(QueryPerformanceCounter|QueryPerformanceFrequency|CreateWaitableTimerExW|SetWaitableTimer|GetModuleHandleW|GetTickCount64|ExitProcess|CreateMutexW|GetLastError|CloseHandle)$/.test(name)?'kernel32':/^(CreateCompatibleDC|CreateDIBSection|SelectObject|DeleteObject|DeleteDC|GetDeviceCaps)$/.test(name)?'gdi32': name=='Shell_NotifyIconW'?'shell32':name=='PlaySoundW'?'winmm':'user32'
 defs[mod].push(name)
}
for(const [n,items] of Object.entries(defs))fs.writeFileSync('build/'+n+'.def','LIBRARY '+n.toUpperCase()+'.dll\nEXPORTS\n'+items.join('\n')+'\n')
