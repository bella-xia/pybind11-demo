from c_lib import adv_fns


if __name__ == '__main__':
    print('===> Test return value policies')
    buf = adv_fns.DataBuffer()
    print('create DataBuffer instance', buf)
     
    data_cp, data_ref = buf.getDataCopy(), buf.getDataRef()
    data_mv, data_own = buf.getDataMove(), buf.getDataOwner()
    print('created four instances of data using different value policies')
    print('initial values:')
    print('[cp, ref, mv, own]', data_cp.meta, data_ref.meta, data_mv.meta, data_own.meta)
    
    data_cp.meta = 1
    print('set by_copy to 1:')
    print('[cp, ref, mv, own]', data_cp.meta, data_ref.meta, data_mv.meta, data_own.meta)

    data_ref.meta = 2
    print('set by_reference to 2:') 
    print('[cp, ref, mv, own]', data_cp.meta, data_ref.meta, data_mv.meta, data_own.meta)
   
    data_mv.meta = 3
    print('set by_move to 3:')
    print('[cp, ref, mv, own]', data_cp.meta, data_ref.meta, data_mv.meta, data_own.meta)

    data_own.meta = 4
    print('set by_ownership to 4:')
    print('[cp, ref, mv, own]', data_cp.meta, data_ref.meta, data_mv.meta, data_own.meta)

    print('\n===> Test keep-alive policies')
    nurse_meta = adv_fns.Nurse.NurseMeta();
    print('nurse meta initialized to', nurse_meta.id, nurse_meta.spec)
    nurse_meta.id = 1
    nurse_meta.spec = 'Dr. Burn'
    print('nurse meta modified to', nurse_meta.id, nurse_meta.spec)

    nurse = adv_fns.Nurse(nurse_meta)
    print('initialize nurse with meta info', nurse.get_id(), nurse.get_spec()) 
    print(f'initialized nurse with {str(nurse.get_num_patients())} patients') 

    patient1 = adv_fns.Nurse.Patient()
    patient2 = adv_fns.Nurse.Patient()
    patient1.id = 1
    patient2.id = 2
    print('intialized two patients with ids', patient1.id, patient2.id)

    nurse.append(patient1)
    nurse.append(patient2)
    print(f'currently nurse has {str(nurse.get_num_patients())} patients') 

    patient_at_1 = nurse.get_patient(0)
    patient_at_2 = nurse.get_patient(1)
    patient_at_3 = nurse.get_patient(2)
    print('patient getters:', patient_at_1, patient_at_2, patient_at_3)

    print('\n===> Test using python objects as arguments')
    printer = adv_fns.PyObjectPrinter()
    printer.print_dict({'foo': 123, 'bar': 'hello'})

