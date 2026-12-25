// BF manual cases (first drafts, not yet compared case by case)

//@proto
extern "C" const s8 data_02157c78[4];
extern "C" const s8 data_02157c54[];
//@end

//@case 0x9d
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int v = ((const IArray<H2Pair> *)P(0x36ac))->At(0).b;
        int msg = 0x31;
        switch (a1) {
        case 6: msg = 0x30; break;
        case 7: msg = 0x2f; break;
        case 0xc: msg = 0x2e; break;
        }
        int k;
        switch (a3) {
        case 0x34: k = 0x15; break;
        case 0x35: k = 0x13; break;
        case 0x36: k = 0x14; break;
        case 0x37: case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e:
        case 0x3f: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
        case 0x47: case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e:
        case 0x4f: case 0x50: case 0x51: case 0x52: {
            AnimalRec *r = &data_021c0e20->animals[a3 - 0x37];
            if (r->kind == 1) {
                int base;
                if (r->a.flag2) {
                    base = 7;
                } else if (r->unk0_3 > 0x14) {
                    base = 6;
                } else if (r->unk0_3 > 0xd) {
                    base = 5;
                } else {
                    base = 4;
                }
                k = base + r->a.k1.unk0 * 4;
            } else if (r->kind == 2) {
                if (r->a.flag2) {
                    k = 0x12;
                } else {
                    k = r->unk0_3 > 0xd ? 0x11 : 0x10;
                }
            } else if (r->kind == 3) {
                k = r->unk0_3 > 6 ? 1 : 0;
            } else if (r->kind == 4) {
                k = r->unk0_3 > 6 ? 3 : 2;
            } else {
                return 1;
            }
            break;
        }
        default:
            return 1;
        }
        StateArgSub s = {a2, a3, k, v};
        StateArg t;
        t.unk0 = 2;
        t.sub = s;
        *(StateArg *)P(0x3690) = t;
        StateMachine_Post1((StateMachine *)P(0x3680), 0xc, msg);
        return 1;
//@end

//@case 0xa9
        int recipe = Dish_GetRecipe(func_020a0f58(0x98));
        int k = func_0209e35c(recipe);
        int s = func_020a0f58(0x69);
        if (s == 1 && k != 0) { PUSH(5); return 1; }
        if (s == 2 && k != 1) { PUSH(5); return 1; }
        if (s == 3 && k != 3) { PUSH(5); return 1; }
        if (s == 4 && k != 2) { PUSH(5); return 1; }
        if (s == 5 && k != 4) { PUSH(5); return 1; }
        if (s == 6 && k != 5) { PUSH(5); return 1; }
        if (s == 0) { PUSH(5); return 1; }
        if (s == 7 && !(recipe == 0x31 || recipe == 0x32 || recipe == 0x33 || recipe == 0x34 ||
                        recipe == 0x36 || recipe == 0x37 || recipe == 0x38 || recipe == 0x39 ||
                        recipe == 0x3a || recipe == 0x35 || recipe == 0x3b || recipe == 0x3c ||
                        recipe == 0x3d)) {
            PUSH(5);
            return 1;
        }
        u32 a, b;
        func_0209e494(recipe, &a, &b);
        int diff = a - b;
        int res = 4;
        u32 i;
        if ((u32)(recipe - 0x31) <= 0xc) {
            for (i = 0; i < 4; i++) {
                if (data_02157c78[i] < diff) {
                    res = i;
                    break;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (data_02157c54[k * 4 + i] < diff) {
                    res = i;
                    break;
                }
            }
        }
        PUSH(res);
        return 1;
//@end

//@case 0x12e
        int a1 = POP();
        int a2 = POP();
        if (a1 > 0) {
            switch (a2) {
            case 0:
                switch (a1) {
                case 1: func_020bbf14(0x76c); break;
                case 2: func_020bbf14(0x76d); break;
                case 3: func_020bbf14(0x76e); break;
                case 4: func_020bbf14(0x76f); break;
                case 7: func_020bbf14(0x771); break;
                }
                break;
            case 1:
                switch (a1) {
                case 1: func_020bbf14(0x77e); break;
                case 2: func_020bbf14(0x77f); break;
                case 3: func_020bbf14(0x780); break;
                case 4: func_020bbf14(0x781); break;
                case 7: func_020bbf14(0x783); break;
                }
                break;
            case 2:
                switch (a1) {
                case 1: func_020bbf14(0x78a); break;
                case 2: func_020bbf14(0x78b); break;
                case 3: func_020bbf14(0x78c); break;
                case 4: func_020bbf14(0x78d); break;
                case 7: func_020bbf14(0x78f); break;
                }
                break;
            case 3:
                switch (a1) {
                case 1: func_020bbf14(0x778); break;
                case 2: func_020bbf14(0x779); break;
                case 3: func_020bbf14(0x77a); break;
                case 4: func_020bbf14(0x77b); break;
                case 7: func_020bbf14(0x77d); break;
                }
                break;
            case 4:
                switch (a1) {
                case 1: func_020bbf14(0x772); break;
                case 2: func_020bbf14(0x773); break;
                case 3: func_020bbf14(0x774); break;
                case 4: func_020bbf14(0x775); break;
                case 7: func_020bbf14(0x777); break;
                }
                break;
            case 5:
                switch (a1) {
                case 1: func_020bbf14(0x784); break;
                case 2: func_020bbf14(0x785); break;
                case 3: func_020bbf14(0x786); break;
                case 4: func_020bbf14(0x787); break;
                case 7: func_020bbf14(0x789); break;
                }
                break;
            }
        }
        func_020bb87c(a2, a1);
        return 1;
//@end
