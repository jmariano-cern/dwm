void
gaplessgrid(Monitor *m) {
	unsigned int n, cols, rows, cn, rn, i, cx, cy, cw, ch;
	Client *c;

	for(n = 0, c = nexttiled(m->clients); c; c = nexttiled(c->next), n++) ; // set n to number windows
	if(n == 0)
		return;

	/* grid dimensions */
	// get number of cols and rows for grid
	for(cols = 0; cols <= n/2; cols++)
		if(cols*cols >= n)
			break;
	if(n == 5) /* set layout against the general calculation: not 1:2:2, but 2:3 */
		cols = 2;
	rows = n/cols;

	/* window geometries */
	if (m->drawwithgaps)
		cw = cols ? (m->ww - m->gappx) / cols : (m->ww - m->gappx); // m->ww is (windowable) width of current monitor
	else
		cw = cols ? m->ww / cols : m->ww; // m->ww is (windowable) width of current monitor
	// so if no cols, us whole width for column, else use width/col
	cn = 0; /* current column number */
	rn = 0; /* current row number */
	for(i = 0, c = nexttiled(m->clients); c; i++, c = nexttiled(c->next)) {
		if(i/rows + 1 > cols - n%cols)
			rows = n/cols + 1;
		if (m->drawwithgaps)
			ch = rows ? (m->wh - m->gappx) / rows : (m->wh - m->gappx);
		else
			ch = rows ? m->wh / rows : m->wh;
		cx = m->wx + cn*cw;
		cy = m->wy + rn*ch;
		if (m->drawwithgaps)
			resize(c, cx + 1.5*m->gappx, cy + 1.5*m->gappx, cw - 2 * c->bw - 2 * m->gappx, ch - 2 * c->bw - 2 * m->gappx, False);
		else
			resize(c, cx, cy, cw - 2 * c->bw, ch - 2 * c->bw, False);
		rn++;
		if(rn >= rows) {
			rn = 0;
			cn++;
		}
	}
}
