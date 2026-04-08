## Pawn 클래스로 3D캐릭터 만들기

+ GameMode, GameController, Pawn, IMC, IA 를 이용한 3D캐릭터
+ 캐릭터는 WASD 로 이동처리, 마우스로 카메라 회전(좌우 - 캐릭터 같이 회전, 상하 - 스프링암만 회전)
<br><br>

+ 드론 WASD로 전후좌우 이동, space 로 상승, LeftShift로 하강 구현
+ Q로 왼쪽 Roll, E로 오른쪽 Roll, 마우스로 Pitch, Yaw 회전
+ 비행중에는 중력 적용, LineTrace로 바닥과 충돌했는지 확인
+ '탭'키를 눌러 캐릭터와 드론의 Possess 변경 및 IMC 변경 (기본은 드론)
+ 캐릭터와 드론 모두 가속도와 마찰력을 이용해서 Tick에서 이동 처리
+ 드론은 지상에선 마찰력이 더 크고 공중에선 마찰력이 적음, 에디터에서 이동 관련 값 조절 가능
+ 임시로 간단한 애니메이션만 출력