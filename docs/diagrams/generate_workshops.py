"""Generate activity diagrams; Python standard library only, not a build dependency."""
from generate import Diagram, BLUE, TEAL, ORANGE, RED, INK, MUTED, PALE, LINE



def photo(d, x, y, w, h, tint=False):
    d.rect(x, y, w, h, '#f9dfbd' if tint else '#d9efff', LINE)
    d.circle(x+w*.76, y+h*.25, h*.11, RED if tint else ORANGE)
    d.poly([(x,y+h),(x+w*.35,y+h*.3),(x+w*.65,y+h)], '#bc6064' if tint else TEAL, 'none')
    d.poly([(x+w*.4,y+h),(x+w*.75,y+h*.45),(x+w,y+h)], '#e19e84' if tint else '#66bcb1', 'none')


def images():
    d=Diagram(10, '사진을 열고, 바꾸고, 다시 저장한다', '이미지 활동 계획 · 원본 데이터와 화면에 적용한 효과를 구분하기')
    d.text(56,235,'1  불러오기',27,BLUE,True)
    photo(d,56,270,340,235)
    d.text(56,548,'파일 → CPU 픽셀 → GPU 텍스처',22,MUTED)
    d.arrow(413,388,495,388)
    d.text(520,235,'2  편집하기',27,TEAL,True)
    photo(d,520,270,340,235,True)
    for i,(label,color,amount) in enumerate([('R',RED,180),('G',TEAL,90),('B',BLUE,125),('A',MUTED,210)]):
        y=550+i*34
        d.text(520,y+7,label,21,color,True)
        d.line(565,y,830,y,LINE,7)
        d.line(565,y,565+amount,y,color,7)
        d.circle(565+amount,y,7,color)
    d.arrow(882,388,960,388,TEAL)
    d.text(985,235,'3  결과 저장',27,BLUE,True)
    photo(d,985,270,350,235,True)
    d.text(985,548,'픽셀 읽기 → 선택 형식 저장',23,MUTED)
    d.text(985,591,'다시 열어 크기·색·알파 확인',22,MUTED)
    d.text(56,620,'확대 · 회전 · 자르기',24,INK,True)
    d.text(56,661,'필터 · 붓 · 이미지 합성',24,INK,True)
    d.footer('사진 읽기·쓰기는 파일 처리 코드가 맡고, 화면 색 계산과 효과는 셰이더로 실험한다.')
    d.save(10)


def meshes():
    d=Diagram(9,'메시의 점과 면을 직접 편집한다','메시 활동 계획 · 물체 전체의 이동과 형상 데이터의 수정을 구분하기')
    d.text(56,235,'불러오기 / 만들기',27,BLUE,True)
    d.cube(85,335,170,filled=False)
    d.text(56,570,'정점 + 인덱스 + UV + 법선',23,MUTED)
    d.arrow(348,420,454,420)
    d.text(480,235,'선택하고 바꾸기',27,TEAL,True)
    pts=[(490,340),(675,300),(675,520),(490,520)]
    d.poly(pts,PALE,BLUE)
    d.line(490,340,675,520,BLUE)
    d.poly([(490,340),(675,300),(675,520)],'#fee3d9',ORANGE)
    for x,y in pts:d.circle(x,y,8,BLUE)
    d.circle(675,300,11,RED)
    d.arrow(650,340,675,300,RED)
    d.text(702,315,'정점 이동',22,RED)
    d.arrow(590,410,590,350,TEAL)
    d.text(520,590,'면 선택·삭제 / 법선 재계산',23,MUTED)
    d.arrow(818,420,926,420,TEAL)
    d.text(958,235,'저장하고 비교하기',27,BLUE,True)
    d.box(958,310,375,120,'모델 파일','선택 형식으로 내보내기')
    d.arrow(1145,440,1145,492)
    d.box(958,510,375,120,'다시 불러온 메시','정점·면·UV·법선 확인',TEAL)
    d.text(56,657,'추가 실험: 점·선·면 표시 전환 / 경계 상자 / 크기 측정',25,INK,True)
    d.footer('Transform은 배치를, 정점 편집은 형상을 바꾼다. 장면 전체 저장은 별도 활동이다.')
    d.save(9)


def effects():
    d=Diagram(12,'한 장면에서 여러 화면 효과를 만든다','효과 활동 계획 · 중간 렌더 결과를 다음 단계의 입력으로 사용하기')
    d.text(56,235,'장면',27,BLUE,True)
    d.rect(56,280,335,300,PALE,LINE)
    d.cube(115,390,135)
    d.arrow(410,425,490,425)
    d.text(520,235,'화면 밖 렌더링',27,TEAL,True)
    d.rect(520,280,335,300,'white',TEAL)
    d.cube(579,390,135)
    d.text(548,553,'FBO · 컬러 / 깊이',23,TEAL,True)
    d.arrow(874,425,954,425,TEAL)
    d.text(985,235,'효과를 적용한 화면',27,BLUE,True)
    d.rect(985,280,350,300,'#182c43',LINE)
    d.cube(1045,390,135,ORANGE)
    d.text(56,654,'그림자 · 투명도 · 반사',25,INK,True)
    d.text(520,654,'필터 · HDR · 블룸',25,INK,True)
    d.text(985,654,'원본과 비교 / 캡처',25,INK,True)
    d.footer('여러 패스가 필요하면 읽는 텍스처와 쓰는 텍스처를 번갈아 사용한다. 그림은 효과의 개념 예시다.')
    d.save(12)


def animation():
    d=Diagram(13,'시간을 움직이면 장면의 상태가 바뀐다','애니메이션 활동 계획 · 재생 / 정지 / 특정 시간으로 이동')
    d.text(56,235,'키프레임과 보간',27,BLUE,True)
    d.line(100,487,795,487,MUTED,3)
    for x,y,label in [(130,390,'0초'),(420,330,'1초'),(710,270,'2초')]:
        d.cube(x,y,64)
        d.circle(x+30,487,8,BLUE)
        d.text(x+30,530,label,24,BLUE,True,'middle')
    d.arrow(235,365,385,335,TEAL)
    d.arrow(525,305,675,275,TEAL)
    d.text(56,610,'위치·회전 보간 → 현재 자세 → 렌더링',25,INK,True)
    d.text(56,660,'같은 시간으로 돌아가 결과 비교',24,MUTED)
    d.rect(900,222,435,460,'white',LINE)
    d.text(925,267,'파티클의 수명',27,TEAL,True)
    for i in range(24):
        x=1110+((i*37)%201-100)*(.3+i/22)
        y=600-i*12
        d.circle(x,y,max(3,11-i*.32),[ORANGE,RED,'#f5c87a'][i%3])
    d.text(925,647,'생성 → 이동 → 소멸',24,MUTED)
    d.footer('프레임마다 고정 거리로 이동하는 대신 시간으로 계산한다. 파티클은 위치·속도·남은 수명을 가진다.')
    d.save(13)


def performance():
    d=Diagram(14,'같은 장면을 더 적은 비용으로 그린다','성능 활동 계획 · 아래 막대 길이는 개념 예시이며 실제 측정값이 아님')
    d.text(56,235,'물체마다 그리기 호출',27,BLUE,True)
    for i in range(6):
        x=80+(i%3)*120;y=320+(i//3)*145
        d.cube(x,y,52)
        d.arrow(x+26,y+66,x+26,y+104,BLUE)
    d.text(56,610,'호출 수 증가',25,MUTED)
    d.text(520,235,'같은 메시를 묶어 그리기',27,TEAL,True)
    for i in range(6):d.cube(540+(i%3)*105,320+(i//3)*145,52)
    d.line(538,555,840,555,TEAL)
    d.arrow(689,555,689,588,TEAL)
    d.text(540,630,'인스턴싱: 여러 Transform',24,TEAL,True)
    d.text(985,235,'같은 조건에서 비교',27,BLUE,True)
    for y,label,w,color in [(330,'변경 전',285,BLUE),(450,'변경 후',170,TEAL)]:
        d.text(985,y,label,23,color,True)
        d.rect(985,y+25,w,40,color)
    d.text(985,585,'CPU / GPU 시간',24,INK,True)
    d.text(985,627,'품질과 누락 여부도 확인',23,MUTED)
    d.footer('물체 수·해상도·VSync·하드웨어를 기록한다. 컬링·LOD·안티앨리어싱은 하나씩 바꾸며 비교한다.')
    d.save(14)


if __name__ == '__main__':
    for generate in [images,meshes,effects,animation,performance]:
        generate()
    print('Generated 5 workshop concept diagrams.')
