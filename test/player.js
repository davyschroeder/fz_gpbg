/* Plays the browser version of the game from a script, in Node. The same commands as test/player.c (see there),
   and the same lines and pictures come out, so the two versions can be compared. */
const fs=require('fs'),path=require('path');
const G=require(path.join(__dirname,'..','web','gpbg.js'));
const KEY={u:1,d:2,l:4,r:8,o:16,b:32};
let g=G.newGame(1,G.newSave(),null);
const frames=n=>{for(let i=0;i<n;i++)G.gameFrame(g)};
const out=[];
for(const line of fs.readFileSync(0,'utf8').split('\n')){
 const [cmd,arg,n]=line.trim().split(/\s+/);
 if(!cmd)continue;
 if(cmd==='seed')g=G.newGame(+arg,G.newSave(),null);
 else if(cmd==='debug')G.toggleDebug(g);
 else if(cmd==='clear'){g.save.stars[+arg]=+n;g.save.best[+arg]=G.D.levels[+arg][2]}
 else if(cmd==='pig')g.save.pig=+arg;
 else if(cmd==='play'){G.levelLoad(g,+arg);G.setState(g,G.St.Play)}
 else if(cmd==='start')G.startLevel(g,+arg);
 else if(cmd==='nocrit')g.ncrit=0;
 else if(cmd==='noslam')g.bnext=1<<30;
 else if(cmd==='cats'){g.nb=g.boss[0];for(let i=0;i<g.nb;i++){g.bx[i]=g.boss[2][i*2];g.by[i]=g.boss[2][i*2+1]}}
 else if(cmd==='wait'){for(let i=0;i<300&&g.bstage!==G.BPlaying;i++)frames(1)}
 else if(cmd==='tp'){g.px=+arg;g.py=+n}
 else if(cmd==='k'){for(const c of arg){g.keysHit|=KEY[c]||0;g.keysDown|=KEY[c]||0;frames(1);g.keysDown=0;frames(3)}}
 else if(cmd==='hold'){g.keysHit|=KEY[arg[0]]||0;g.keysDown|=KEY[arg[0]]||0;frames(+n);g.keysDown=0}
 else if(cmd==='f')frames(+arg);
 else if(cmd==='demo'){
  let bad=0;
  for(const ch of arg){const c=ch.toLowerCase(),pushes=g.pushes,ok=G.step(g,c==='l'?-1:c==='r'?1:0,c==='u'?-1:c==='d'?1:0);g.anim=0;if(!ok||(g.pushes>pushes)!==(ch<'a'))bad++}
  out.push(`demo bad=${bad} complete=${G.levelComplete(g)?1:0} moves=${g.moves} pushes=${g.pushes} veg=${g.vegLeft}`);
 }
 else if(cmd==='state')out.push(`st=${g.st} lv=${g.lv} moves=${g.moves} pushes=${g.pushes} veg=${g.vegLeft} px=${g.px} py=${g.py} nb=${g.nb} win=${g.winT} defeat=${g.defeatT} stars=${G.starsNow(g)} bstage=${g.bstage} bhp=${g.bhp} bphase=${g.bphase} sel=${g.sel} tick=${g.tick} rng=${g.rng}`);
 else if(cmd==='hash'){let h=2166136261;for(let i=0;i<g.fb.length;i++)h=Math.imul(h^g.fb[i],16777619)>>>0;out.push('hash='+h.toString(16).padStart(8,'0'))}
 else if(cmd==='dump'){
  const b=Buffer.alloc(g.fb.length);
  for(let i=0;i<g.fb.length;i++){let r=0;for(let k=0;k<8;k++)if(g.fb[i]&(1<<k))r|=0x80>>k;b[i]=r}
  fs.writeFileSync(path.join(process.env.OUT||'.',arg+'.pbm'),Buffer.concat([Buffer.from(`P4\n${G.W} ${G.H}\n`),b]));
 }
 else if(cmd==='app'){}
 else{console.error('unknown command: '+cmd);process.exit(2)}
}
process.stdout.write(out.join('\n')+(out.length?'\n':''));
